#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <queue>
#include <cmath>
#include <numeric>
#include <set>
#include <map>
#include <unordered_set>
#include <functional>
#include <climits>
#include <stack>
using namespace std; const int INF=1e9;
void need(bool x,const char*m){if(!x)throw runtime_error(m);}
struct Step{int v,w;};

// Generic QuotientForge for a finite deterministic partial weighted unary algebra.
// A must provide: n(), k(), obs(s), step(s,symbol,Step&).
template<class A> vector<int> quotient(const A& a){
    vector<int> c(a.n()); for(int s=0;s<a.n();++s)c[s]=a.obs(s);
    for(;;){
        map<vector<int>,int> id; vector<int> d(a.n());
        for(int s=0;s<a.n();++s){
            vector<int> key{c[s]};
            for(int x=0;x<a.k();++x){ Step e; if(a.step(s,x,e)) key.insert(key.end(),{c[e.v],e.w}); else key.insert(key.end(),{-1,0}); }
            auto [it,_]=id.emplace(key,(int)id.size()); d[s]=it->second;
        }
        if(d==c)return c; c.swap(d);
    }
}

struct RawGrid{ // literal algebra (a,b) --c/|c|--> (b,c), used only to test generic QF
    int m,C; vector<array<unsigned char,8>> d; vector<unsigned char>w;
    RawGrid(int m):m(m),C(1){for(int i=0;i<m;++i)C*=3; d.resize(C);w.resize(C);for(int x=0;x<C;++x){int y=x;for(int r=0;r<m;++r)d[x][r]=y%3,w[x]+=y%3,y/=3;}}
    int n()const{return C*C;} int k()const{return C;}
    bool ok(int a,int b,int c)const{for(int r=0;r<m;++r)if(d[a][r]+d[b][r]+(r?d[b][r-1]:0)+(r+1<m?d[b][r+1]:0)+d[c][r]<2)return false;return true;}
    int obs(int s)const{return ok(s/C,s%C,0);}
    bool step(int s,int c,Step&e)const{int a=s/C,b=s%C;if(!ok(a,b,c))return false;e={b*C+c,w[c]};return true;}
};

struct Grid{ // source-faithful grid quotient: state = (current column b, residual demand rho)
    struct S{int b,r;}; int m,C; vector<array<unsigned char,8>> d; vector<unsigned char>w; vector<S>s; unordered_map<unsigned long long,int>id; vector<int>off,to,init;
    Grid(int m):m(m),C(1){
        for(int i=0;i<m;++i)C*=3; d.resize(C);w.resize(C);
        for(int x=0;x<C;++x){int y=x;for(int r=0;r<m;++r)d[x][r]=y%3,w[x]+=y%3,y/=3;}
        for(int b=0;b<C;++b){ function<void(int,int,int)> f=[&](int r,int q,int p){if(r==m){id[key(b,q)]=s.size();s.push_back({b,q});return;}int z=vert(b,r),n=z>=2?1:z==1?2:3;for(int x=0;x<n;++x)f(r+1,q+p*x,p*3);};f(0,0,1); }
        init.resize(C);for(int b=0;b<C;++b)init[b]=id.at(key(b,def(0,b)));
        off.assign(s.size()+1,0);for(int u=0;u<(int)s.size();++u){int q=s[u].r,n=1;for(int r=0;r<m;++r)n*=3-q%3,q/=3;off[u+1]=n;}for(int u=0;u<(int)s.size();++u)off[u+1]+=off[u];
        to.resize(off.back());vector<int>cur=off;for(int u=0;u<(int)s.size();++u)cols(s[u].r,[&](int c){to[cur[u]++]=id.at(key(c,def(s[u].b,c)));});
    }
    unsigned long long key(int b,int r)const{return 1ULL*b*C+r;}
    int vert(int b,int r)const{return d[b][r]+(r?d[b][r-1]:0)+(r+1<m?d[b][r+1]:0);}
    int def(int a,int b)const{int q=0,p=1;for(int r=0;r<m;++r)q+=p*max(0,2-(int)d[a][r]-vert(b,r)),p*=3;return q;}
    template<class F>void cols(int q,F f)const{array<unsigned char,8>lo{};for(int r=0;r<m;++r)lo[r]=q%3,q/=3;auto g=[&](auto&&g,int r,int c,int p)->void{if(r==m){f(c);return;}for(int x=lo[r];x<3;++x)g(g,r+1,c+p*x,p*3);};g(g,0,0,1);}
    vector<int> start()const{vector<int>v(s.size(),INF);for(int b=0;b<C;++b)v[init[b]]=min(v[init[b]],(int)w[b]);return v;}
    vector<int> next(const vector<int>&v)const{vector<int>z(s.size(),INF);for(int u=0;u<(int)s.size();++u)if(v[u]<INF)for(int e=off[u];e<off[u+1];++e){int t=to[e];z[t]=min(z[t],v[u]+w[s[t].b]);}return z;}
    int ans(const vector<int>&v)const{int z=INF;for(int u=0;u<(int)s.size();++u)if(!s[u].r)z=min(z,v[u]);return z;}
};

int F(int m,int n){switch(m){case 1:return 2*((n+2)/3);case 2:return n+1;case 3:return 3*n/2+1;case 4:return 2*n-(n-9)/10;case 5:return (23*n+26)/10;case 6:return (41*n+32)/15;case 7:return (34*n+34)/11+(n%11==8);case 8:return (46*n+44)/13;}return -1;}
bool shift(const vector<int>&a,const vector<int>&b,int c){if(a.size()!=b.size())return 0;for(int i=0;i<(int)a.size();++i)if((a[i]>=INF)!=(b[i]>=INF)||(a[i]<INF&&b[i]!=a[i]+c))return 0;return 1;}
struct Cert{int m,states;long long edges;int N,p,c,from;};
const Cert certs[]={
 {1,6,14,3,3,2,1},{2,23,140,5,2,2,1},
 {3,95,1472,15,4,6,1},{4,389,15412,67,10,19,49},{5,1595,161572,30,10,23,19},
 {6,6538,1693600,30,15,41,17},{7,26802,17753984,24,11,34,9},{8,109872,186116432,34,13,46,19}
};
void local(){for(int a=0;a<3;++a)for(int u=0;u<3;++u)for(int b=0;b<3;++b)for(int d=0;d<3;++d)for(int c=0;c<3;++c)need((a+u+b+d+c>=2)==(c>=max(0,2-a-u-b-d)),"local quotient");}
void test(const Cert&x){
    Grid g(x.m); need((int)g.s.size()==x.states && (long long)g.to.size()==x.edges,"count");
    vector<int>d=g.start(),base; for(int n=1;n<=x.N+x.p;++n){int a=g.ans(d);if(n>=x.from)need(a==F(x.m,n),"formula");if(n==x.N)base=d;if(n==x.N+x.p)need(shift(base,d,x.c),"recurrence");d=g.next(d);} 
    cout<<"w"<<x.m<<": "<<g.s.size()<<" states, "<<g.to.size()<<" edges, d["<<x.N+x.p<<"]=d["<<x.N<<"]+"<<x.c<<"  OK\n";
}
int main(int argc,char**argv){
    local(); // 3^5 exhaustive proof of the residual quotient identity
    auto q=quotient(RawGrid(3)); need(*max_element(q.begin(),q.end())+1==85,"generic QF"); // raw 729 -> 85
    if(argc==2&&string(argv[1])!="all"){int m=stoi(argv[1]);for(auto x:certs)if(x.m==m){test(x);return 0;}return 2;}
    for(auto x:certs)test(x);
}
