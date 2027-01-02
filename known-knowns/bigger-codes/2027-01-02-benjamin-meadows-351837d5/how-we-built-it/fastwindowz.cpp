// fastwindow: refill windows with the invariant basefree conflict graph built only once.
// Rows contain complete-orbit ids. In orbit mode all words of each orbit are removed; in word mode
// only the first word of each listed orbit is removed. Candidate ordering differs from multiwindowms,
// so random search trajectories differ, but the graph is the same up to isomorphism.
// usage: fastwindowz code group listfile outprefix --seed S --iters I [--reps R] [--unit orbit|word] [--writeequal 0/1]
#include "/inputs/src/cwlib64.hpp"
#include <array>
#include <sstream>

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

int main(int argc,char**argv){
 init_binom();C=make_cell(26,6,11);
 if(argc<5){fprintf(stderr,"usage: fastwindowz code group listfile outprefix --seed S --iters I [--reps R] [--unit orbit|word] [--writeequal 0/1]\n");return 2;}
 u64 seed=1;long long iters=5000;int reps=1,writeequal=0;string unit="orbit";
 for(int i=5;i+1<argc;i+=2){string a=argv[i];
  if(a=="--seed")seed=strtoull(argv[i+1],0,10);else if(a=="--iters")iters=atoll(argv[i+1]);
  else if(a=="--reps")reps=atoi(argv[i+1]);else if(a=="--unit")unit=argv[i+1];
  else if(a=="--writeequal")writeequal=atoi(argv[i+1]);
  else{fprintf(stderr,"bad option %s\n",a.c_str());return 2;}
 }
 if((argc-5)%2){fprintf(stderr,"bad trailing\n");return 2;}
 if(unit!="orbit"&&unit!="word"){fprintf(stderr,"bad unit\n");return 2;}
 read_group(argv[2]);vector<u64> code;string er;
 if(!read_code(argv[1],C,code,er)||!check_code(C,code,er)){fprintf(stderr,"bad code %s\n",er.c_str());return 2;}
 sort(code.begin(),code.end());vector<char> present(1u<<26,0),assigned(1u<<26,0);for(u64 x:code)present[x]=1;
 vector<vector<u64>> orbits;vector<u64> core,filler;
 for(u64 x:code){if(assigned[x])continue;vector<u64> o=orbit_words(x);bool full=true;for(u64 y:o)if(!present[y])full=false;if(full){orbits.push_back(o);for(u64 y:o){assigned[y]=1;core.push_back(y);}}}
 for(u64 x:code)if(!assigned[x])filler.push_back(x);sort(core.begin(),core.end());sort(filler.begin(),filler.end());
 printf("input %zu core %zu orbits %zu filler %zu\n",code.size(),core.size(),orbits.size(),filler.size());fflush(stdout);
 int N=BIN[26][11],NS=BIN[26][9];
 vector<unsigned short> cnt(N,0);for(u64 z:core)for_ball(C,z,[&](u64 y){cnt[rank_word(y)]++;});
 vector<char> iscore(1u<<26,0);for(u64 x:core)iscore[x]=1;vector<u64> basefree;u64 xx=(1ULL<<11)-1;
 for(int kk=0;kk<N;kk++){if(!iscore[xx]&&cnt[kk]==0)basefree.push_back(xx);if(kk+1<N){u64 lo=xx&-xx,r=xx+lo;xx=(((r^xx)>>2)/lo)|r;}}
 int B=basefree.size();printf("base free %d\n",B);fflush(stdout);
 // Basefree induced conflict graph, built once.
 Graph bg=build_graph(C,basefree);
 printf("base graph E %lld\n",(long long)bg.adj.size()/2);fflush(stdout);
 // CSR rows: weight-9 subset rank -> basefree vertices containing it.
 vector<int> roff(NS+1,0);
 for(int i=0;i<B;i++)for_subsets(basefree[i],9,[&](u64 s){roff[rank_word(s)+1]++;return true;});
 for(int i=0;i<NS;i++)roff[i+1]+=roff[i];
 vector<int> radj(roff[NS]),fillptr(roff.begin(),roff.end()-1);
 for(int i=0;i<B;i++)for_subsets(basefree[i],9,[&](u64 s){radj[fillptr[rank_word(s)]++]=i;return true;});
 // fixed positions of incumbent filler inside every graph
 vector<int> basepos(N,-1);for(int i=0;i<B;i++)basepos[rank_word(basefree[i])]=i;
 vector<int> fillerpos;bool badf=false;for(u64 y:filler){int p=basepos[rank_word(y)];if(p<0)badf=true;else fillerpos.push_back(p);}
 if(badf){fprintf(stderr,"BUG filler outside basefree\n");return 5;}
 vector<vector<int>> sets;{ifstream lf(argv[3]);string line;while(getline(lf,line)){if(line.empty()||line[0]=='#')continue;istringstream ss(line);vector<int> v;int z;while(ss>>z)v.push_back(z);if(!v.empty())sets.push_back(v);}}
 vector<int> seenrank(N,0);int stamp=0;
 for(int pos=0;pos<(int)sets.size();pos++){
  vector<u64> rem;for(int q:sets[pos]){if(q==-1)continue;if(q<0||q>=(int)orbits.size()){fprintf(stderr,"bad orbit %d\n",q);return 2;}if(unit=="orbit")rem.insert(rem.end(),orbits[q].begin(),orbits[q].end());else rem.push_back(orbits[q][0]);}
  sort(rem.begin(),rem.end());rem.erase(unique(rem.begin(),rem.end()),rem.end());
  vector<u64> all;stamp++;
  for(u64 z:rem)for_ball(C,z,[&](u64 y){u64 rr=rank_word(y);if(seenrank[rr]!=stamp){seenrank[rr]=stamp;all.push_back(y);}});
  vector<u64> extra;
  for(u64 y:all){
   int cr=0;for(u64 z:rem)if(y==z||pc(y&z)>=9)cr++;
   if((int)cnt[rank_word(y)]-cr==0&&(int)cnt[rank_word(y)]!=0)extra.push_back(y);
  }
  sort(extra.begin(),extra.end());int U=extra.size(),V=B+U;
  vector<int> start=fillerpos;
  bool miss=false;vector<int> rpos;
  for(u64 y:rem){auto it=lower_bound(extra.begin(),extra.end(),y);if(it==extra.end()||*it!=y)miss=true;else{int q=it-extra.begin();rpos.push_back(B+q);start.push_back(B+q);}}
  printf("set %d orbits",pos);for(int q:sets[pos])printf(" %d",q);printf(" K %d extra %d baseline %zu miss %d\n",V,U,start.size(),(int)miss);fflush(stdout);
  if(miss)continue;
  // Degrees: start from base graph, add extra-extra and extra-base edges.
  vector<long long> deg(V,0);for(int i=0;i<B;i++)deg[i]=bg.deg(i);
  vector<pair<int,int>> newe;
  vector<int> mark(B,-1);
  for(int a=0;a<U;a++){
   int av=B+a;u64 x=extra[a];
   for(int b=a+1;b<U;b++)if(pc(x&extra[b])>=9)newe.push_back({av,B+b});
   // base neighbours through shared 9-subsets, deduplicated by mark
   int stamp2=a;
   for_subsets(x,9,[&](u64 s){int r=rank_word(s);for(int ii=roff[r];ii<roff[r+1];ii++){int v=radj[ii];if(mark[v]!=stamp2){mark[v]=stamp2;newe.push_back({av,v});}}return true;});
  }
  for(auto&e:newe){deg[e.first]++;deg[e.second]++;}
  Graph g;g.V=V;g.off.assign(V+1,0);for(int i=0;i<V;i++)g.off[i+1]=g.off[i]+deg[i];g.adj.assign(g.off[V],-1);
  // copy base adjacency
  for(int v=0;v<B;v++){
   long long dst=g.off[v],src=bg.off[v],bn=bg.off[v+1]-bg.off[v];
   for(long long z=0;z<bn;z++)g.adj[dst+z]=bg.adj[src+z];
   deg[v]=bn; // reuse deg as fill cursor for base vertices
  }
  for(int v=B;v<V;v++)deg[v]=0;
  for(auto&e:newe){
   int a=e.first,b=e.second;
   g.adj[g.off[a]+deg[a]++]=b;
   g.adj[g.off[b]+deg[b]++]=a;
  }
  long long EE=g.adj.size()/2;
  for(int rep=0;rep<reps;rep++){
   mt19937_64 rrng(seed+(u64)pos*1000003+(u64)rep*9176);
   vector<int> I=max_independent(g,start,rrng,iters);
   printf("set %d rep %d alpha %zu baseline %zu gain %+zd E %lld\n",pos,rep,I.size(),start.size(),(long long)I.size()-(long long)start.size(),EE);fflush(stdout);
   bool imp=(int)I.size()>(int)start.size();
   if(imp||(writeequal&&(int)I.size()==(int)start.size())){
    vector<u64> out;vector<char> rw(1u<<26,0);for(u64 y:rem)rw[y]=1;for(u64 y:core)if(!rw[y])out.push_back(y);
    for(int v:I){if(v<B)out.push_back(basefree[v]);else out.push_back(extra[v-B]);}
    sort(out.begin(),out.end());
    if(!check_code(C,out,er)){fprintf(stderr,"BUG invalid %s\n",er.c_str());return 5;}
    string path=string(argv[4])+(imp?"-pos":"-eq")+to_string(pos)+"-rep"+to_string(rep)+".txt";
    write_code(path.c_str(),C,out,imp?"fastwindow positive":"fastwindow equal");
    if(imp)printf("RESULT improve pos %d rep %d M %zu\n",pos,rep,out.size());else printf("EQUALWRITE pos %d rep %d M %zu\n",pos,rep,out.size());fflush(stdout);
   }
  }
 }
}
