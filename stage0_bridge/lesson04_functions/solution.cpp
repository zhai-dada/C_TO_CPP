#include "lesson_check.h"

int area(int w, int h);
double area(double r);
int power(int base, int exp = 2);
inline int twice(int x);
int apply(int x, int (*fn)(int));

int area(int w, int h) { return w * h; }
double area(double r) { return 3.14159265358979323846 * r * r; }

int power(int base, int exp)
{
	int result = 1;
	for (int i = 0; i < exp; ++i)
		result *= base;
	return result;
}

inline int twice(int x) { return x * 2; }

int apply(int x, int (*fn)(int)) { return fn(x); }

int main()
{
	CHECK_EQ(area(3, 4), 12);
	CHECK_NEAR(area(1.0), 3.14159265358979323846, 1e-9);
	CHECK_EQ(power(3), 9);
	CHECK_EQ(power(2, 5), 32);
	CHECK_EQ(twice(21), 42);
	CHECK_EQ(apply(5, [](int v)
				   { return v * v; }),
			 25);

	CHECK_REPORT();
}
