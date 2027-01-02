// Fixed-core maximum independent set search for the filler graph of a seed code.
// The core is the complete group-orbit core of `corecode`; every start word outside that core
// must lie in the resulting basefree graph.  Orbit-aware iterated local search, deterministic seeds.
// usage: fixedmis corecode group startcode outprefix --seed S --iters I --threads T [--mode M] [--chunk C]
#include "/inputs/src/cwlib64.hpp"
#include <array>
#include <sstream>
#include <thread>
#include <mutex>
#include <atomic>
#include <unordered_map>

static Cell C;
typedef array<int,26> Perm;
struct Elem{Perm p;u64 tab[4][128];};
static vector<Elem> GRP;
static inline u64 app(const Elem&e,u64 x){return e.tab[0][x&127]|e.tab[1][(x>>7)&127]|e.tab[2][(x>>14)&127]|e.tab[3][(x>>21)&127];}
static void read_group(const char*path){
 ifstream f(path);if(!f){fprintf(stderr,"cannot open group\n");exit(2);}string line;int ln=0;
 while(getline(f,line)){ln++;if(line.empty()||line[0]=='#')continue;istringstream ss(line);Perm p;bool bad=false;
  for(int i=0;i<26;i++)if(!(ss>>p[i]))bad=true;int z=0;if(ss>>z)bad=true;if(bad){fprintf(stderr,"bad group line %d\n",ln);exit(2);}
  vector<char> seen(26,0);for(int i=0;i<26;i++){if(p[i]<0||p[i]>=26||seen[p[i]]){fprintf(stderr,"nonperm\n");exit(2);}seen[p[i]]=1;}
  Elem el;el.p=p;for(int c=0;c<4;c++)for(int v=0;v<128;v++){u64 y=0;for(int i=0;i<7;i++)if((v>>i)&1&&c*7+i<26)y|=1ULL<<p[c*7+i];el.tab[c][v]=y;}GRP.push_back(el);
 }
}
static vector<u64> orbit_words(u64 x){vector<u64> o;for(auto&e:GRP)o.push_back(app(e,x));sort(o.begin(),o.end());o.erase(unique(o.begin(),o.end()),o.end());return o;}

struct Params{
 int mode=1;
 int chunk=25000;
 int orbitpct=65;       // percent of perturbations that are orbit-directed in modes >=1
 int soft=1;            // allow limited valleys before undo
 int orbitdeep=3;       // maximum same-orbit forced insertions in one perturbation
};

struct Walker{
 const Graph&g;
 mt19937_64 rng;
 const vector<int>&orbitof;
 const vector<vector<int>>&orbits;
 const vector<char>&goodorbit;
 Params pr;
 vector<char> inS;
 vector<int> tight,sol,solPos,fr,frPos,orbcnt;
 vector<long long> age;long long clk=0;
 vector<int> stack_;vector<char> inStack;vector<int> oneT;
 vector<int> mark;int stamp=0;
 vector<pair<int,char>> log_;bool logging=false;
 int maxsolsize=0;
 Walker(const Graph&G,mt19937_64 R,const vector<int>&oo,const vector<vector<int>>&ov,const vector<char>&og,Params p):
  g(G),rng(R),orbitof(oo),orbits(ov),goodorbit(og),pr(p){
  int V=g.V;inS.assign(V,0);tight.assign(V,0);solPos.assign(V,-1);frPos.assign(V,-1);
  age.assign(V,0);inStack.assign(V,0);mark.assign(V,0);orbcnt.assign(orbits.size(),0);
  for(int v=0;v<V;v++)addFree(v);
 }
 inline void addFree(int v){if(frPos[v]<0){frPos[v]=fr.size();fr.push_back(v);}}
 inline void delFree(int v){int p=frPos[v];if(p<0)return;int l=fr.back();fr[p]=l;frPos[l]=p;fr.pop_back();frPos[v]=-1;}
 void insert(int v){
  inS[v]=1;delFree(v);solPos[v]=sol.size();sol.push_back(v);age[v]=++clk;
  int o=orbitof[v];if(o>=0)orbcnt[o]++;
  for(long long i=g.off[v];i<g.off[v+1];i++){int u=g.adj[i];if(tight[u]++==0)delFree(u);}
  if(logging)log_.push_back({v,1});
 }
 void remove(int v){
  inS[v]=0;int p=solPos[v],l=sol.back();sol[p]=l;solPos[l]=p;sol.pop_back();solPos[v]=-1;age[v]=++clk;
  int o=orbitof[v];if(o>=0)orbcnt[o]--;
  for(long long i=g.off[v];i<g.off[v+1];i++){int u=g.adj[i];if(--tight[u]==0)addFree(u);else if(tight[u]==1)oneT.push_back(u);}
  if(tight[v]==0)addFree(v);
  if(logging)log_.push_back({v,0});
 }
 void push(int v){if(inS[v]&&!inStack[v]){inStack[v]=1;stack_.push_back(v);}}
 void fillFree(){while(!fr.empty()){int v=fr[rng()%fr.size()];insert(v);push(v);}}
 void flushOneTight(){
  for(int u:oneT){if(inS[u]||tight[u]!=1)continue;for(long long i=g.off[u];i<g.off[u+1];i++)if(inS[g.adj[i]]){push(g.adj[i]);break;}}
  oneT.clear();
 }
 bool trySwap(int x){
  static thread_local vector<int> L;L.clear();
  for(long long i=g.off[x];i<g.off[x+1];i++){int u=g.adj[i];if(!inS[u]&&tight[u]==1)L.push_back(u);}
  if((int)L.size()<2)return false;
  // Try a few random pairs first, then all pairs for small L.  Randomization diversifies equal plateaus.
  int trials=(int)L.size()*(int)L.size();
  if(pr.mode>=2){
   for(int z=0;z<min(trials,80);z++){
    int u=L[rng()%L.size()],v=L[rng()%L.size()];if(u==v)continue;
    bool adj=false;for(long long i=g.off[u];i<g.off[u+1];i++)if(g.adj[i]==v){adj=true;break;}
    if(!adj){remove(x);insert(u);insert(v);push(u);push(v);return true;}
   }
  }
  for(size_t a=0;a+1<L.size();a++){
   int u=L[a];++stamp;for(long long i=g.off[u];i<g.off[u+1];i++)mark[g.adj[i]]=stamp;
   for(size_t b=a+1;b<L.size();b++){int v=L[b];if(mark[v]==stamp)continue;remove(x);insert(u);insert(v);push(u);push(v);return true;}
  }
  return false;
 }
 void localSearch(){
  for(;;){
   fillFree();flushOneTight();
   if(stack_.empty())return;
   int x=stack_.back();stack_.pop_back();inStack[x]=0;
   if(inS[x])trySwap(x);
  }
 }
 void forceInsert(int v){
  for(long long i=g.off[v];i<g.off[v+1];i++)if(inS[g.adj[i]])remove(g.adj[i]);
  insert(v);push(v);
 }
 int pickOld(){
  int best=-1;
  for(int k=0,tries=0;k<4&&tries<64;tries++){
   int v=rng()%g.V;if(inS[v])continue;k++;if(best<0||age[v]<age[best])best=v;
  }
  return best;
 }
 int pickOrbitVertex(){
  // Prefer a good self-compatible orbit already partially occupied, but not complete.
  // A few random probes avoid maintaining a complex bucket structure.
  int bestv=-1,bestscore=-1000000;
  for(int z=0;z<8;z++){
   int v=rng()%g.V;int o=orbitof[v];if(o<0)continue;
   if(pr.mode<3&&!goodorbit[o])continue;
   int occ=orbcnt[o],sz=orbits[o].size();
   if(occ>=sz)continue;
   int sc=0;
   if(occ>0)sc+=100;
   sc+=min(occ,10)*14;
   sc+=min(sz,25);
   if(occ==0)sc-=30;
   if(!goodorbit[o]&&pr.mode<3)sc-=1000;
   if(inS[v])sc-=15;
   if(sc>bestscore){bestscore=sc;bestv=v;}
  }
  return bestv;
 }
 void perturb(){
  bool useorbit=pr.mode>=1&&(int)(rng()%100)<pr.orbitpct;
  if(useorbit){
   int seedv=pickOrbitVertex();
   if(seedv>=0){
    int o=orbitof[seedv];
    int did=0;
    if(pr.mode>=3){
     // Coordinated orbit-pack move: build a random internal independent subset of this orbit,
     // usually anchored on vertices already in the solution, then force all its missing members.
     vector<int> cur,miss;
     for(int v:orbits[o])(inS[v]?cur:miss).push_back(v);
     for(int z=(int)miss.size()-1;z>0;z--){int q=rng()%(z+1);swap(miss[z],miss[q]);}
     if(rng()%3==0)for(int z=(int)cur.size()-1;z>0;z--){int q=rng()%(z+1);swap(cur[z],cur[q]);}
     vector<int> pack;
     auto compatible_with_pack=[&](int v){
      for(int u:pack){
       bool adj=false;
       for(long long ii=g.off[v];ii<g.off[v+1];ii++)if(g.adj[ii]==u){adj=true;break;}
       if(adj)return false;
      }
      return true;
     };
     for(int v:cur)if(compatible_with_pack(v))pack.push_back(v);
     int room=max(1,pr.orbitdeep);
     if(rng()%5==0)room=25;
     for(int v:miss){
      if((int)pack.size()>=room&&(int)pack.size()>(int)cur.size())break;
      if(compatible_with_pack(v))pack.push_back(v);
     }
     for(int v:pack)if(!inS[v]){forceInsert(v);did++;}
    }else{
     // force several currently missing words from this one orbit; usually 1-3, sometimes deeper
     int want=1+(int)(rng()%max(1,pr.orbitdeep));
     if(rng()%23==0)want=min((int)orbits[o].size(),5+(int)(rng()%8));
     vector<int> miss;
     for(int v:orbits[o])if(!inS[v])miss.push_back(v);
     for(int z=(int)miss.size()-1;z>0;z--){int q=rng()%(z+1);swap(miss[z],miss[q]);}
     for(int v:miss){
      if(did>=want)break;
      bool confl=false;for(long long ii=g.off[v];ii<g.off[v+1];ii++){int u=g.adj[ii];if(inS[u]&&orbitof[u]==o){confl=true;break;}}
      if(!confl){forceInsert(v);did++;}
     }
    }
    if(did)return;
   }
  }
  int k=(rng()%16==0)?2+(int)(rng()%3):1;
  for(int j=0;j<k;j++){int v=pickOld();if(v>=0)forceInsert(v);}
 }
 void undo(){
  logging=false;
  for(size_t i=log_.size();i-- >0;){
   if(log_[i].second)remove(log_[i].first);else insert(log_[i].first);
  }
  log_.clear();oneT.clear();
  for(int v:stack_)inStack[v]=0;stack_.clear();
  logging=true;
 }

};

int main(int argc,char**argv){
 init_binom();C=make_cell(26,6,11);
 if(argc<5){fprintf(stderr,"usage: fixedmis corecode group startcode outprefix --seed S --iters I --threads T [--mode M] [--chunk C]\n");return 2;}
 u64 seed=1;long long iters=100000;int threads=1;Params pr;
 for(int i=5;i+1<argc;i+=2){string a=argv[i];
  if(a=="--seed")seed=strtoull(argv[i+1],0,10);else if(a=="--iters")iters=atoll(argv[i+1]);
  else if(a=="--threads")threads=atoi(argv[i+1]);else if(a=="--mode")pr.mode=atoi(argv[i+1]);
  else if(a=="--chunk")pr.chunk=atoi(argv[i+1]);else if(a=="--orbitpct")pr.orbitpct=atoi(argv[i+1]);
  else if(a=="--soft")pr.soft=atoi(argv[i+1]);else if(a=="--orbitdeep")pr.orbitdeep=atoi(argv[i+1]);
  else{fprintf(stderr,"bad option %s\n",a.c_str());return 2;}
 }
 if((argc-5)%2){fprintf(stderr,"bad trailing\n");return 2;}
 read_group(argv[2]);vector<u64> seedcode;string er;
 if(!read_code(argv[1],C,seedcode,er)||!check_code(C,seedcode,er)){fprintf(stderr,"bad corecode %s\n",er.c_str());return 2;}
 sort(seedcode.begin(),seedcode.end());vector<char> present(1u<<26,0),assigned(1u<<26,0);for(u64 x:seedcode)present[x]=1;
 vector<vector<u64>> coreorbits;vector<u64> core;
 for(u64 x:seedcode){if(assigned[x])continue;vector<u64> o=orbit_words(x);bool full=true;for(u64 y:o)if(!present[y])full=false;if(full){coreorbits.push_back(o);for(u64 y:o){assigned[y]=1;core.push_back(y);}}}
 sort(core.begin(),core.end());
 printf("corecode %zu fixedcore %zu coreorbits %zu\n",seedcode.size(),core.size(),coreorbits.size());fflush(stdout);
 int N=BIN[26][11];
 vector<unsigned short> cnt(N,0);for(u64 z:core)for_ball(C,z,[&](u64 y){cnt[rank_word(y)]++;});
 vector<char> iscore(1u<<26,0);for(u64 x:core)iscore[x]=1;vector<u64> basefree;u64 xx=(1ULL<<11)-1;
 for(int kk=0;kk<N;kk++){if(!iscore[xx]&&cnt[kk]==0)basefree.push_back(xx);if(kk+1<N){u64 lo=xx&-xx,r=xx+lo;xx=(((r^xx)>>2)/lo)|r;}}
 int B=basefree.size();printf("basefree %d\n",B);fflush(stdout);
 Graph g=build_graph(C,basefree);
 long long ee=g.adj.size()/2;
 int mindeg=1<<30,maxdeg=0,isolated=0;double sumdeg=0;
 for(int v=0;v<B;v++){int d=g.deg(v);mindeg=min(mindeg,d);maxdeg=max(maxdeg,d);sumdeg+=d;if(!d)isolated++;}
 printf("graph V %d E %lld avgdeg %.2f mindeg %d maxdeg %d isolated %d\n",B,ee,sumdeg/B,mindeg,maxdeg,isolated);fflush(stdout);
 vector<int> vofrank(N,-1);for(int i=0;i<B;i++)vofrank[rank_word(basefree[i])]=i;
 // read start and extract its non-fixed-core independent part
 vector<u64> stcode;if(!read_code(argv[3],C,stcode,er)||!check_code(C,stcode,er)){fprintf(stderr,"bad start %s\n",er.c_str());return 2;}
 vector<int> start;int missing=0,coreseen=0;
 for(u64 x:stcode){if(binary_search(core.begin(),core.end(),x)){coreseen++;continue;}int r=rank_word(x);int v=vofrank[r];if(v<0)missing++;else start.push_back(v);}
 if(coreseen!=(int)core.size()||missing){fprintf(stderr,"start incompatible with fixed core: coreseen %d/%zu missing %d\n",coreseen,core.size(),missing);return 3;}
 sort(start.begin(),start.end());
 for(size_t i=1;i<start.size();i++)if(start[i]==start[i-1]){fprintf(stderr,"duplicate start vertex\n");return 3;}
 printf("start alpha %zu target total %zu\n",start.size(),core.size()+start.size());fflush(stdout);
 // Orbits of basefree vertices under the same coordinate group.
 unordered_map<u64,int> oid;vector<vector<int>> orbits;vector<int> orbitof(B,-1);
 for(int i=0;i<B;i++){
  vector<u64> o=orbit_words(basefree[i]);u64 canon=o[0];
  auto it=oid.find(canon);int id;
  if(it==oid.end()){id=orbits.size();oid[canon]=id;orbits.push_back({});}else id=it->second;
  orbitof[i]=id;orbits[id].push_back(i);
 }
 for(auto&o:orbits){sort(o.begin(),o.end());o.erase(unique(o.begin(),o.end()),o.end());}
 vector<char> goodorbit(orbits.size(),0);int good=0,completegood=0;
 for(int z=0;z<(int)orbits.size();z++){
  bool ok=true;for(size_t a=0;a<orbits[z].size()&&ok;a++)for(size_t b=a+1;b<orbits[z].size();b++)if(pc(basefree[orbits[z][a]]&basefree[orbits[z][b]])>=9){ok=false;break;}
  goodorbit[z]=ok;if(ok){good++;if(orbits[z].size()==25)completegood++;}
 }
 printf("basefree TL-orbits %zu selfcompatible %d complete25-good %d\n",orbits.size(),good,completegood);fflush(stdout);
 atomic<int> globalbest((int)start.size());mutex wmu;string outprefix=argv[4];
 vector<thread> ts;vector<vector<int>> results(threads);
 for(int t=0;t<threads;t++){
  ts.emplace_back([&,t](){
   mt19937_64 rr(seed+(u64)t*1000003);
   Walker w(g,rr,orbitof,orbits,goodorbit,pr);
   // Rewrite a copy of run with writing here (kept inside lambda for simpler locking).
   for(int v:start)if(!w.inS[v])w.insert(v);
   for(int v:start)w.push(v);
   w.localSearch();w.logging=true;w.log_.clear();
   size_t refbest=w.sol.size();long long sinceimp=0;
   printf("thread %d initial %zu\n",t,w.sol.size());fflush(stdout);
   for(long long it=0;it<iters&&(int)w.sol.size()<g.V;it++){
    w.perturb();w.localSearch();int ss=w.sol.size();
    if(ss>globalbest.load()){
     int old=globalbest.load();
     while(ss>old&&!globalbest.compare_exchange_weak(old,ss)){}
     if(ss>old){
      vector<int> copy=w.sol;sort(copy.begin(),copy.end());
      vector<u64> out=core;for(int v:copy)out.push_back(basefree[v]);sort(out.begin(),out.end());
      string er2;
      if(!check_code(C,out,er2))fprintf(stderr,"BUG invalid %s\n",er2.c_str());
      else{
       string path=outprefix+"-M"+to_string(out.size())+"-t"+to_string(t)+".txt";
       write_code(path.c_str(),C,out,"lineage: MEA-26-6-11-13928");
       lock_guard<mutex> lk(wmu);
       printf("IMP thread %d it %lld alpha %d total %zu path %s\n",t,it,ss,out.size(),path.c_str());fflush(stdout);
      }
     }
    }
    if((size_t)ss>=refbest){sinceimp=0;refbest=ss;w.log_.clear();continue;}
    sinceimp++;size_t gap=refbest-ss;bool doundo;
    if(!pr.soft)doundo=(gap>=2||(w.rng()%2==0)||w.log_.size()>200000);
    else{
     if(gap==1)doundo=(w.rng()%5==0);
     else if(gap==2)doundo=(w.rng()%2==0);
     else doundo=(w.rng()%4!=0);
     if(sinceimp>2500||w.log_.size()>300000)doundo=true;
    }
    if(doundo)w.undo();
    if((it+1)%100000==0){lock_guard<mutex> lk(wmu);printf("thread %d progress %lld alpha %zu ref %zu global %d\n",t,it+1,w.sol.size(),refbest,globalbest.load());fflush(stdout);}
   }
   if(w.sol.size()<refbest)w.undo();
   w.logging=false;results[t]=w.sol;sort(results[t].begin(),results[t].end());
   lock_guard<mutex> lk(wmu);printf("thread %d done alpha %zu global %d\n",t,results[t].size(),globalbest.load());fflush(stdout);
  });
 }
 for(auto&x:ts)x.join();
 // Write final per-thread equal/lower states for diversity, and the best if somehow unwritten.
 int best=globalbest.load();
 for(int t=0;t<threads;t++){
  vector<u64> out=core;for(int v:results[t])out.push_back(basefree[v]);sort(out.begin(),out.end());
  string path=outprefix+"-final-a"+to_string(results[t].size())+"-t"+to_string(t)+".txt";
  write_code(path.c_str(),C,out,"lineage: MEA-26-6-11-13928");
 }
 printf("DONE best alpha %d total %zu\n",best,core.size()+(size_t)best);fflush(stdout);
}
