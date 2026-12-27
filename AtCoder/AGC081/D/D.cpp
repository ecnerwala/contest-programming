#include <bits/stdc++.h>
#include <cassert>

int main() {
	std::ios_base::sync_with_stdio(false), std::cin.tie(nullptr);

	return 0;
}

// This is rank 2: c_i = k * (c_{i-1} + c_{i+1}) for some (possibly zero) k
// We can uniquely write this of the form
// [1 0]
// [0 1]
// [x y]
// [z w]
//
// *
//
// [a b c d e]
// [f g h i j]
//
// Where every pair after the first a/f is normalized to det 1 with the previous row.
// There are p+1 different possible fractions in each slot.
// You can't pick the same as the previous row, so there are exactly p choices for each.
//
// Also, an entry is 0 iff (a,f) dot (x,y) = 0, i.e. the row and column are reciprocal inverses of each other.
//
// To canonicalize further, just take the reciprocal inverse of rows.
//
// This means that we need them to be distinct.
//
