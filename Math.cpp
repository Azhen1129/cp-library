namespace Math {
	template<typename T,typename E,typename M>
	T squaring_pow(T acc,T a,E e,M merge) {// e 要是正整数
		while(e) { if(e&1) acc=merge(acc,a); a=merge(a,a); e>>=1; } return acc;
	}
	template<typename T,typename E>
	T squaring_pow(T acc,T a,E e) {// e 要是正整数
		while(e) { if(e&1) acc*=a; a*=a; e>>=1; } return acc;
	}
	template<typename T,typename E>
	T squaring_mod_pow(T acc,T a,E e,T mod) {// e 要是正整数
		while(e) { if(e&1) acc=acc*a%mod; a=a*a%mod; e>>=1; } return acc;
	}
	template<typename T>
	T floor_sqrt(T n) {// O(1)
		if(n<2) return n;
		if constexpr(sizeof(T)<=8) {
			const ui128 N=(ui128)n;
			T x=(T)std::sqrt(double(n));
			while((ui128)x*x>N) x--;
			while((ui128)(x+1)*(x+1)<=N) x++;
			return x;
		}
		else {
			const T TWO64=(T)~0ULL+1;
			auto le=[&](T k) { return k<TWO64&&k*k<=n; };
			T x=(T)std::sqrt((double)n);
			x+=(x>>50)+8;
			T y=(x+n/x)>>1;
			while(le(y+1)) y++;
			while(!le(y)) y--;
			return y;
		}
	}
	template<typename T>
	bool issquare(T n) {
		if constexpr(std::is_signed_v<T>) if(n<0) return false;
		T r=floor_sqrt(n);
		return r*r==n;
	}
	template<typename T=vector<int>>
	int mex(const T&A) { 
		const int N=A.size();
		vector<char> has(N+1,false);
		for(auto x:A) if(x>=0&&x<=N) has[x]=true;
		rep(i,0,N+1) if(!has[i]) return i;
		return N+1;// 理论上不可能
	}
	template<typename T>
	struct ExtGcd { T g; T x; T y; };// g = gcd(a,b) >= 0；a*x + b*y = g（x 是 a 的系数，y 是 b 的系数）
	// 返回 g = gcd(a, b) (>= 0)，并给出 x, y 使  a*x + b*y = g
	// 前提：a >= 0, b >= 0；T 要有符号（用 ll）
	template<typename T>
	ExtGcd<T> exgcd(T a,T b) {
		T x0=1,y0=0,x1=0,y1=1;// 当前 a = x0*A + y0*B，b = x1*A + y1*B（A,B 是入参最初的值）
		while(b) {
			const T q=a/b;
			const T r=a-q*b;
			a=b; b=r;
			const T nx=x0-q*x1;
			const T ny=y0-q*y1;
			x0=x1; y0=y1;
			x1=nx; y1=ny;
		}
		return {a,x0,y0};// 此时 b==0：a 就是 gcd，x0、y0 就是 A、B 的系数
	}
	template<typename T>
	T inv_fermat(T a,T mod) {// mod 要是素数,a%mod!=0
		return squaring_mod_pow((T)1,a,mod-2,mod);
	}
	template<typename T>
	T inv_exgcd(T a,T mod) {// gcd(a, mod)==1，a 要在 [0, mod) 内，T 要有符号
		T x=exgcd(a,mod).x%mod;
		if(x<0) x+=mod;
		return x;// 返回 [0,mod) 内的逆元：a*x ≡ 1 (mod mod)
	}
	template<typename T>
	vector<T> divisors(T n) {// 正因数，升序，n<=0 返回空
		if(n<=0) return {};
		vector<pair<T,int>> f;
		T m=n;
		auto strip=[&](T p) {
			int e=0;
			while(m%p==0) { m/=p; e++; }
			if(e) f.push_back({p,e});
		};
		strip(2); strip(3);
		T r=floor_sqrt(m);
		for(T p=5,st=2; p<=r; p+=st,st=6-st) {// 只测 6k±1
			if(m%p) continue;
			strip(p); r=floor_sqrt(m);// m 变小，上界跟着收紧
		}
		if(m>1) f.push_back({m,1});
		vector<T> d{1};
		for(auto [p,e]:f) {
			int s=d.size();
			T pw=1;
			rep(_,1,e+1) {
				pw*=p;
				rep(i,0,s) d.push_back(d[i]*pw);
			}
		}
		sort(all(d));
		return d;
	}
	// 离散化版
	// Equal 必须显式写：false=严格，true=相等也计入
	// cmp: less<>() 默认（升序：> / >=），greater<>()（降序：< / <=）
	template<bool Equal,typename C,typename Cmp=less<>>
	ll inv_count(const C&A,Cmp cmp={}) requires requires(const typename C::value_type&a) { cmp(a,a); } {
		using T=typename C::value_type;
		const int N=A.size();
		vector<T> vals;
		vals.reserve(N);
		for(const auto&x:A) vals.push_back(x);
		sort(all(vals),cmp);
		auto eq=[&](const T&a,const T&b) { return !cmp(a,b)&&!cmp(b,a); };
		vals.erase(unique(all(vals),eq),vals.end());
		const int M=vals.size();
		vector<int> bit(M+1,0);
		ll ans=0;
		int done=0;
		constexpr int S=Equal?0:1;
		for(const auto&x:A) {
			const int r=lower_bound(all(vals),x,cmp)-vals.begin();
			int le=0;
			for(int j=r+S;j>0;j-=j&-j) le+=bit[j];
			ans+=done-le;
			for(int j=r+1;j<=M;j+=j&-j) bit[j]++;
			done++;
		}
		return ans;
	}
	// 指定 M 版：A[i] ∈ [0, M)
	template<bool Equal,typename C,typename Cmp=less<>>
	ll inv_count(const C&A,int M,Cmp cmp={}) {
		vector<int> bit(M+1,0);
		const bool desc=cmp(1,0);
		ll ans=0;
		int done=0;
		constexpr int S=Equal?0:1;
		for(const auto&x:A) {
			const int v=x;
			const int k=desc?M-1-v:v;
			int le=0;
			for(int j=k+S;j>0;j-=j&-j) le+=bit[j];
			ans+=done-le;
			for(int j=k+1;j<=M;j+=j&-j) bit[j]++;
			done++;
		}
		return ans;
	}
};
// https://github.com/Azhen1129/cp-library/blob/main/Math.cpp