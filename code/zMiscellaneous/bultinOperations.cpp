#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
//popcnt(x) (Population Count): Counts total '1' bits.
#define popcnt(x) __builtin_popcountll(x)
//ctz(x) (Count Trailing Zeros): Counts '0' from the right up to the 
//first '1'. 0-indexed position of the lowest set bit.
//Example: ctz(1100) = 2. (Undefined if x = 0).
#define ctz(x)    __builtin_ctzll(x)
//clz(x) (Count Leading Zeros): Counts '0' from the left down to the 
//first '1'. (Undefined if x = 0). Find highest bit position (0-indexed) using `63 - clz(x)`.
#define clz(x)    __builtin_clzll(x)
//ffs(x) (Find First Set): Finds the position of the first '1' bit from the 
//right using 1-indexing. 
//Example: ffs(1100) = 3. (Returns 0 if x = 0).
#define ffs(x)    __builtin_ffsll(x)
//parity(x): Returns 1 if total '1' bits is odd; 0 if even.
#define parity(x) __builtin_parityll(x)