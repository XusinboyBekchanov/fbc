/*
   Loaded with LD_PRELOAD into the ARM unit tests when they run through QEMU.

   LDM, STM, LDRD and STRD need an aligned address on ARM. On real hardware the
   Linux kernel handles the alignment fault and does the access, but QEMU's user
   mode sends a SIGBUS to the program instead. The runtime library is compiled to
   such instructions, and some tests have strings and doubles in packed structures.
   This does the same as the kernel for ARM (not Thumb) instructions; everything
   else is reported and ends the program.
*/
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <ucontext.h>

static int fixup(mcontext_t *m)
{
	unsigned long *r = &m->arm_r0;
	unsigned int op;
	int rn, i;

	if (m->arm_cpsr & 0x20)
		return 0; /* Thumb */

	op = *(unsigned int *)m->arm_pc;
	rn = (op >> 16) & 15;

	if ((op & 0x0e000000) == 0x08000000) {
		/* LDM, STM */
		int size = 4 * __builtin_popcount(op & 0xffff);
		int up = (op >> 23) & 1, pre = (op >> 24) & 1;
		unsigned long base = r[rn], end = up ? base + size : base - size;
		unsigned long p = up ? base + (pre ? 4 : 0) : end + (pre ? 0 : 4);

		if (op & 0x00200000)
			r[rn] = end;
		for (i = 0; i < 16; i++) {
			if (!(op & (1u << i)))
				continue;
			if (op & 0x00100000) {
				memcpy(&r[i], (void *)p, 4);
				if (i == 15)
					return 1;
			} else {
				memcpy((void *)p, &r[i], 4);
			}
			p += 4;
		}
		r[15] += 4;
		return 1;
	}

	if ((op & 0x0e1000d0) == 0x000000d0) {
		/* LDRD, STRD */
		unsigned long ofs = (op & 0x00400000) ? (((op >> 4) & 0xf0) | (op & 15)) : r[op & 15];
		unsigned long base = r[rn], end = (op & 0x00800000) ? base + ofs : base - ofs;
		unsigned long p = (op & 0x01000000) ? end : base;
		int rt = (op >> 12) & 15;

		if (op & 0x20)
			memcpy((void *)p, &r[rt], 8);
		else
			memcpy(&r[rt], (void *)p, 8);
		if (!(op & 0x01000000) || (op & 0x00200000))
			r[rn] = end;
		r[15] += 4;
		return 1;
	}

	return 0;
}

static void handler(int sig, siginfo_t *info, void *context)
{
	mcontext_t *m = &((ucontext_t *)context)->uc_mcontext;

	if (fixup(m))
		return;
	fprintf(stderr, "signal %d: pc=%lx lr=%lx address=%p\n", sig,
		(unsigned long)m->arm_pc, (unsigned long)m->arm_lr, info->si_addr);
	_exit(1);
}

__attribute__((constructor)) static void init(void)
{
	struct sigaction a;

	memset(&a, 0, sizeof(a));
	a.sa_sigaction = handler;
	a.sa_flags = SA_SIGINFO;
	sigaction(SIGBUS, &a, NULL);
}
