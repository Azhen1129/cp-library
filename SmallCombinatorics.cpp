struct SmallCombinatorics {
	ll N,mod;// N = 所有查询里 n 的上界；mod 任意，不必是素数，也不必和任何东西互素
	vector<ll> tab;// 帕斯卡三角，下三角压平：tab[off(n)+k] = C(n,k)
	vector<ll> fact;// fact[i] = i!
	// vector<ll> der;// 错排数拓展包
	// vector<ll> st2;// 第二类斯特林数拓展包
	static ll off(ll n) { return n*(n+1)/2; }// 第 n 行起始下标
	explicit SmallCombinatorics(ll _N,ll _mod):N(_N),mod(_mod),tab((size_t)off(_N+1)),fact(_N+1)
	// ,der(_N+1)
	// ,st2((size_t)off(_N+1))
	{// O(N^2)，全局构造一次
		tab[off(0)]=1%mod;
		rep(n,1,N+1) {
			tab[off(n)]=1%mod;
			tab[off(n)+n]=1%mod;
			rep(k,1,n) {
				ll s=tab[off(n-1)+k-1]+tab[off(n-1)+k];
				if(s>=mod) s-=mod;
				tab[off(n)+k]=s;
			}
		}
		fact[0]=1%mod;
		rep(i,1,N+1) fact[i]=fact[i-1]*i%mod;
		// der[0]=1%mod;
		// if(N>=1) der[1]=0;
		// rep(i,2,N+1) der[i]=(der[i-1]+der[i-2])*(i-1)%mod;
		// st2[off(0)]=1%mod;
		// rep(n,1,N+1) st2[off(n)+n]=1%mod;
		// rep(n,1,N+1) rep(k,1,n) st2[off(n)+k]=(st2[off(n-1)+k-1]+st2[off(n-1)+k]*k)%mod;
	}
	ll binom(ll n,ll k) const { return k<0||k>n?0:tab[off(n)+k]; }// 组合数，n <= N
	ll perm(ll n,ll k) const { return k<0||k>n?0:binom(n,k)*fact[k]%mod; }// 排列数，n <= N
	ll C(ll n,ll k) const { return binom(n,k); }// 组合数，n <= N
	ll P(ll n,ll k) const { return perm(n,k); }// 排列数，n <= N
	ll compositions(ll n,ll k) const { return n==0&&k==0?1%mod:binom(n-1,k-1); }// 有序拆分数，n - 1 <= N
	ll weak_compositions(ll n,ll k) const { return n==0&&k==0?1%mod:binom(n+k-1,k-1); }// 弱有序拆分数，n + k - 1 <= N
	ll catalan(ll n) const { return (binom(2*n,n)-binom(2*n,n+1)+mod)%mod; }// 卡特兰数，2 * n <= N
	ll multinomial(const vector<ll>&parts) const {// 多项式系数，p >= 0，sum(parts) <= N
		ll res=1%mod;
		ll s=0;
		for(ll p:parts) {
			s+=p;
			res=res*binom(s,p)%mod;
		}
		return res;
	}
	// ll derangement(ll n) const { return der[n]; }// 错排数，n <= N
	// ll stirling2(ll n,ll k) const { return k<0||k>n?0:st2[off(n)+k]; }// 第二类斯特林数，n <= N
	/* 
	 * 组合数：从 n 个人中选 k 个人组队，先选后选不算不同
	 *     cb.binom(n, k)
	 * 
	 * 排列数：从 n 个人中选 k 个人组队，先选后选算不同
	 *     cb.perm(n, k)
	 * 
	 * 有序拆分数：n 颗相同的糖分给 k 个人，每人至少 1 颗
	 *     cb.compositions(n, k)
	 * 
	 * 弱有序拆分数：n 颗相同的糖分给 k 个人，但允许有人 0 颗
	 *     cb.weak_compositions(n, k)
	 * 
	 * 卡特兰数：3 对括号的合法匹配序列
	 *     cb.catalan(3)
	 * 
	 * 多项式系数：有重复元素的排列数，3 个 A、 2 个 B、 1 个 C
	 *     cb.multinomial({3, 2, 1})
	 * 
	 * 错排数：n 个人交换礼物，每人都没拿到自己那份（1, 0, 1, 2, 9, 44, 265, ...）
	 *     cb.derangement(n)
	 * 
	 * 第二类斯特林数：n 个不同的人分进 k 个相同的房间，每个房间不空
	 *     cb.stirling2(n, k)
	 */
};
// https://github.com/Azhen1129/cp-library/blob/main/SmallCombinatorics.cpp