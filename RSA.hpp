long long gcd(long long a, long long b) {
	while (1) {
		if (a == 0)
			return b;
		else if (b == 0)
			return a;
		else if (a == b)
			return a;
		if (a > b) {
			a %= b;
		}
		else if (b > a) {
			b %= a;
		}
	}
}
long long euler(long long p, long long q) {
	return (p - 1) * (q - 1);
}
long long mod_pow(long long a, long long b, long long m) {
	long long r = 1;
	if (b == 0) {
		return 1;
	}
	for (long long i = 0; i < b ; i++)
		r = (r * a) % m;
	return r;
}
long long gen_pub(long long p, long long q) {
	for (long long i = 2; i < euler(p, q); i++) {
		if (gcd(i, euler(p, q)) == 1) {
			return i;
		}
		if (i == euler(p, q) - 1) {
			std::cout << "cannot find e";
			exit(0);
		}
	}
}
long long gen_prv(long long p, long long q,long long e) {
	long long d=1;
	while (1) {
		if ((d * e) % euler(p, q) == 1) {
			return d;
		}
		d++;
	}
}
long long encryption(long long M,long long e_d,long long N) {
	if (M >= N) {
		std::cout << "N(p*q) must bigger then M";
		exit(0);
	}
	return mod_pow(M, e_d, N);
}
long long decryption(long long C,long long e_d, long long N) {
	return mod_pow(C, e_d, N);
}

