struct ConnectedComponents {
	DSU dsu;
	int cnt;// 连通分量个数
	ConnectedComponents(int N):dsu(N),cnt(N) {}// O(N)
	template<typename Range>
	ConnectedComponents(int N,const Range&edges):ConnectedComponents(N) {// O(N+|E|·α(N))
		for(const auto&e:edges) merge(get<0>(e),get<1>(e));// pair / array / tuple 都行
	}
	bool merge(int u,int v) {// O(α(N))
		if(!dsu.merge(u,v)) return false;
		--cnt;
		return true;
	}
	bool same(int u,int v) {// O(α(N))
		return dsu.leader(u)==dsu.leader(v);
	}
	int size(int u) {// O(α(N))
		return -dsu.root[dsu.leader(u)];
	}
	int count() {// O(1)
		return cnt;
	}
	vector<int> all_sizes() {// O(N)，按根下标升序
		vector<int> res;
		rep(u,0,(int)dsu.root.size()) if(dsu.root[u]<0) res.push_back(-dsu.root[u]);
		return res;
	}
	RaggedArray<int> all_members() {// O(N·α(N))，行序与 all_sizes() 一致
		int n=(int)dsu.root.size();
		vector<int> row(n,-1);// 根 -> 行号
		int k=0;
		rep(u,0,n) if(dsu.root[u]<0) row[u]=k++;
		vector<int> start(k+1,0);// 行起点
		rep(u,0,n) start[row[dsu.leader(u)]+1]++;
		rep(i,0,k) start[i+1]+=start[i];
		RaggedArray<int> res;
		res.offsets=start;
		res.data.resize(n);
		vector<int> pos(start.begin(),start.end()-1);
		rep(u,0,n) res.data[pos[row[dsu.leader(u)]]++]=u;// 上一趟已压缩，这次 leader 是 O(1)
		return res;
	}
};
// https://github.com/Azhen1129/cp-library/blob/main/ConnectedComponents.cpp