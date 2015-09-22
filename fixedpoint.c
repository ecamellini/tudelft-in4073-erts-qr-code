#include "main.h"
#include "debug.h"
#include "fixedpoint.h"

/**
 * A constructor to construc a FixedPoint number. N should already be in fixed point notation.
 * Use fp(N,P) instead to get a correctly formated fp number.
 */
FixedPoint fp_cons(int N, int P) {
	FixedPoint R;
	R.n = N;
	R.p = P;
	return R;
}

/*
 * Multiplies two FixedPoint numbers, returns the result.
 * Resulting precision is precision from A
 */
FixedPoint fp_mul(FixedPoint A, FixedPoint B) {
	FixedPoint R;
	R.p = A.p;

	if(R.p != B.p) {
		fp_conv(&B, R.p);
	}
	R.n = (int)(((int64_t)A.n * B.n) >> A.p);
	return R;
}

/*
 * Divides two FixedPoint numbers, returns the result.
 */
FixedPoint fp_div(FixedPoint A, FixedPoint B) {
	FixedPoint R;
	R.p = A.p;

	if(A.p != B.p) {
		fp_conv(&B, A.p);
	}

	R.n = (((int)A.n << (INT_BSIZE - A.p)) / (int)B.n);

	return R;
}

/**
 * Converts FixedPoint to given precision
 */
void fp_conv(FixedPoint* A, int precision) {
	A->n = A->n >> (A->p - precision);
}

void fp_print(FixedPoint A, char *str) {
	uint32_t pos, i, mask, frac, shift;

	//print integer part, easy...
	pos = sprintf(str, "%d.", fp_int(A.n, A.p));

	//due to the way the fraction part is save, this is a bit harder
	//calculate shift with round up
	shift = ((A.p - 1) / 8 + 1) * 8;
	debug_printf("shift = %d \n\r", shift);

	shift = A.p;
	mask = fp_mask(shift);
	frac = fp_frac(A.n, A.p) << (shift - A.p);
	//i = (A.p/2 > 4)? 4 : A.p / 2;
	i = shift/8;

	while(frac != 0 && i > 0) {
		frac = (frac & mask) * 10;
		str[pos++] = '0' + (frac >> shift) % 10;
		i--;
	}

	str[pos] = '\0';

	//debug_printf("%d", A.n);
}
