namespace Sequence {
	template<typename T=vector<int>>
	int mex(const T&A) { 
		const int N=A.size();
		vector<char> has(N+1,false);
		for(auto x:A) if(x>=0&&x<=N) has[x]=true;
		rep(i,0,N+1) if(!has[i]) return i;
		return N+1;// 理论上不可能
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
	// 约定同 inv_count：Equal=false 严格，Equal=true 允许相等；cmp=less<>() 升序，greater<>() 降序
	template<bool Equal,typename C,typename Cmp=less<>>
	int lis_len(const C&A,Cmp cmp={}) requires requires(const typename C::value_type&a) { cmp(a,a); } {
		using T=typename C::value_type;
		vector<T> f;
		f.reserve(A.size());
		for(const auto&x:A) {
			auto it=f.end();
			if constexpr(Equal) it=upper_bound(all(f),x,cmp);
			else it=lower_bound(all(f),x,cmp);
			if(it==f.end()) f.push_back(x);
			else *it=x;
		}
		return (int)f.size();
	}
	template<bool Equal,typename C,typename Cmp=less<>>
	vector<int> lis_idx(const C&A,Cmp cmp={}) requires requires(const typename C::value_type&a) { cmp(a,a); } {
		using T=typename C::value_type;
		const int N=(int)A.size();
		vector<T> f;
		vector<int> pos;
		vector<int> pre(N,-1);
		f.reserve(N); pos.reserve(N);
		for(int i=0;i<N;i++) {
			const auto&x=A[i];
			int l;
			if constexpr(Equal) l=(int)(upper_bound(all(f),x,cmp)-f.begin());
			else l=(int)(lower_bound(all(f),x,cmp)-f.begin());
			pre[i]=l?pos[l-1]:-1;
			if(l==(int)f.size()) { f.push_back(x); pos.push_back(i); }
			else { f[l]=x; pos[l]=i; }
		}
		vector<int> res;
		if(f.empty()) return res;
		res.resize(f.size());
		int cur=pos.back();
		for(int k=(int)f.size()-1;k>=0;k--) { res[k]=cur; cur=pre[cur]; }
		return res;
	}
	template<bool Equal,typename C,typename Cmp=less<>>
	vector<typename C::value_type> lis_seq(const C&A,Cmp cmp={}) requires requires(const typename C::value_type&a) { cmp(a,a); } {
		auto idx=lis_idx<Equal>(A,cmp);
		vector<typename C::value_type> res;
		res.reserve(idx.size());
		for(int i:idx) res.push_back(A[i]);
		return res;
	}
};
using namespace Sequence;
// https://github.com/Azhen1129/cp-library/blob/main/Sequence.cpp