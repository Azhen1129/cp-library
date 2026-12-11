template<typename T>
struct ExtremaNode {
	T mn,mx;
	ExtremaNode():mn(T{}),mx(T{}) {}
	ExtremaNode(T _mn,T _mx):mn(_mn),mx(_mx) {}
	bool operator==(const ExtremaNode&o) const { return mn==o.mn&&mx==o.mx; }
};
template<typename T>
struct ExtremaMerge {
	using Node=ExtremaNode<T>;
	Node operator()(const Node&A,const Node&B) const {
		return {min(A.mn,B.mn),max(A.mx,B.mx)};
	}
};
template<typename T>
struct ClampLazyNode {
	T lo,hi;
	ClampLazyNode():lo(T{}),hi(T{}) {}
	ClampLazyNode(T _lo,T _hi):lo(_lo),hi(_hi) {}
	bool operator==(const ClampLazyNode&o) const { return lo==o.lo&&hi==o.hi; }
};
template<typename T>
struct ClampLazyMerge {
	using Node=ClampLazyNode<T>;
	Node operator()(const Node&A,const Node&B) const {
		return {min(max(A.lo,B.lo),B.hi),min(max(A.hi,B.lo),B.hi)};
	}
};
template<typename T>
struct ClampExtremaMapping {
	ExtremaNode<T> operator()(const ExtremaNode<T>&A,const ClampLazyNode<T>&B) const {
		return {min(max(A.mn,B.lo),B.hi),min(max(A.mx,B.lo),B.hi)};
	}
};
using NumType=int;
using SegNode=ExtremaNode<NumType>;// SegNodeIden = ExtremaNode(INF,-INF)
using SegMerge=ExtremaMerge<NumType>;
using SegLazy=ClampLazyNode<NumType>;// SegLazyIden = ClampLazyNode(-INF,INF)
using SegLazyMerge=ClampLazyMerge<NumType>;
using SegMapping=ClampExtremaMapping<NumType>;
using SetLazySegTree=LazySegTree<SegNode,SegMerge,SegLazy,SegLazyMerge,SegMapping>;
/*
	无操作		{-INF, INF}		等于 SegLazyIden
	区间 chmin v	{-INF, v}
	区间 chmax v	{v, INF}
	区间赋 v		{v, v}
	区间 clamp	{a, b}			夹进 [a,b]
*/
// https://github.com/Azhen1129/cp-library/blob/main/LazySegTreeClampExtrema.cpp