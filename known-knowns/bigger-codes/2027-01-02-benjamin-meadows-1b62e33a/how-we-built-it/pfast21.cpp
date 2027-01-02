// pfast: bucketed prize-collecting local search for positive covered exchanges.
// This is a much faster reimplementation/Extension of the pwalk move evaluation.
// State A is an independent set of outside candidates; score=|A|-|union incumbent blockers|.
// Additions are kept in O(1) buckets keyed by (q,overlap-with-current-blocker-union), avoiding
// the exhaustive pool scan in pwalk.  Deterministic for fixed command-line arguments.
#include "/inputs/src/cwlib64.hpp"
#include <sstream>
#include <unordered_set>
#include <chrono>

struct Cand{u64 x;int q;int id[7];};

// Degree-biased refill ILS copied from winils.cpp; mode>=10 biases free insertion,
// and the units digit controls old/degree-biased perturbation choice.
struct ILSB{
 const Graph&g;mt19937_64&rng;int mode;
 vector<char>inS;vector<int>tight,sol,solPos,fr,frPos,deg;vector<long long>age;long long clk=0;
 vector<int>stack_;vector<char>inStack;vector<int>oneT;vector<int>mark;int stamp=0;
 vector<pair<int,char>>log_;bool logging=false;
 ILSB(const Graph&G,mt19937_64&R,int m):g(G),rng(R),mode(m){
  int V=g.V;inS.assign(V,0);tight.assign(V,0);solPos.assign(V,-1);frPos.assign(V,-1);age.assign(V,0);inStack.assign(V,0);mark.assign(V,0);deg.assign(V,0);
  for(int v=0;v<V;v++){deg[v]=g.deg(v);addFree(v);}
 }
 inline void addFree(int v){if(frPos[v]<0){frPos[v]=fr.size();fr.push_back(v);}}
 inline void delFree(int v){int p=frPos[v];if(p<0)return;int l=fr.back();fr[p]=l;frPos[l]=p;fr.pop_back();frPos[v]=-1;}
 void insert(int v){
  inS[v]=1;delFree(v);solPos[v]=sol.size();sol.push_back(v);age[v]=++clk;
  for(long long i=g.off[v];i<g.off[v+1];i++){int u=g.adj[i];if(tight[u]++==0)delFree(u);}
  if(logging)log_.push_back({v,1});
 }
 void remove(int v){
  inS[v]=0;int p=solPos[v],l=sol.back();sol[p]=l;solPos[l]=p;sol.pop_back();solPos[v]=-1;age[v]=++clk;
  for(long long i=g.off[v];i<g.off[v+1];i++){int u=g.adj[i];if(--tight[u]==0)addFree(u);else if(tight[u]==1)oneT.push_back(u);}
  if(tight[v]==0)addFree(v);if(logging)log_.push_back({v,0});
 }
 void push(int v){if(inS[v]&&!inStack[v]){inStack[v]=1;stack_.push_back(v);}}
 void fillFree(){
  while(!fr.empty()){
   int v;
   if(mode>=10){
    // degree-biased free insertion: choose the lowest-degree of four random free vertices.
    v=fr[rng()%fr.size()];
    for(int z=1;z<4;z++){int u=fr[rng()%fr.size()];if(deg[u]<deg[v]||(deg[u]==deg[v]&&(rng()&1)))v=u;}
   }else v=fr[rng()%fr.size()];
   insert(v);push(v);
  }
 }
 void flushOneTight(){for(int u:oneT){if(inS[u]||tight[u]!=1)continue;for(long long i=g.off[u];i<g.off[u+1];i++)if(inS[g.adj[i]]){push(g.adj[i]);break;}}oneT.clear();}
 bool trySwap(int x){
  static thread_local vector<int>L;L.clear();
  for(long long i=g.off[x];i<g.off[x+1];i++){int u=g.adj[i];if(!inS[u]&&tight[u]==1)L.push_back(u);}
  if(L.size()<2)return false;
  for(size_t a=0;a+1<L.size();a++){
   int u=L[a];++stamp;for(long long i=g.off[u];i<g.off[u+1];i++)mark[g.adj[i]]=stamp;
   for(size_t b=a+1;b<L.size();b++){int v=L[b];if(mark[v]==stamp)continue;remove(x);insert(u);insert(v);push(u);push(v);return true;}
  }
  return false;
 }
 void localSearch(){for(;;){fillFree();flushOneTight();if(stack_.empty())return;int x=stack_.back();stack_.pop_back();inStack[x]=0;if(inS[x])trySwap(x);}}
 void forceInsert(int v){for(long long i=g.off[v];i<g.off[v+1];i++)if(inS[g.adj[i]])remove(g.adj[i]);insert(v);push(v);}
 int pickOld(){
  int best=-1;long long bestscore=0;
  int tries=(mode%10==2)?10:4;
  for(int k=0,tries2=0;k<tries&&tries2<128;tries2++){
   int v=rng()%g.V;if(inS[v])continue;k++;
   long long sc;
   int dm=mode%10;
   if(dm==0){ // original: oldest
    sc=-age[v];
   }else if(dm==1){ // low degree first, age tiebreak
    sc=-(long long)deg[v]*1000000000LL-age[v]/1024;
   }else if(dm==2){ // mostly low degree but not absolute min
    sc=-(long long)deg[v]*1000000LL+(long long)(rng()%1000000);
   }else{ // age plus mild degree bias
    sc=-age[v]-(long long)deg[v]*1000;
   }
   if(best<0||sc>bestscore){best=v;bestscore=sc;}
  }
  return best;
 }
 void undo(){
  logging=false;
  for(size_t i=log_.size();i-- >0;){if(log_[i].second)remove(log_[i].first);else insert(log_[i].first);}
  log_.clear();oneT.clear();for(int v:stack_)inStack[v]=0;stack_.clear();logging=true;
 }
 vector<int>run(const vector<int>&start,long long iters){
  for(int v:start)if(!inS[v])insert(v);
  for(int v:start)push(v);
  localSearch();logging=true;log_.clear();size_t best=sol.size();
  for(long long it=0;it<iters&&(int)sol.size()<g.V;it++){
   int k=(rng()%16==0)?2+(int)(rng()%3):1;
   for(int j=0;j<k;j++){int v=pickOld();if(v>=0)forceInsert(v);}
   localSearch();
   if(sol.size()>=best){best=sol.size();log_.clear();continue;}
   size_t gap=best-sol.size();
   if(gap>=2||rng()%2==0||log_.size()>200000)undo();
  }
  if(sol.size()<best)undo();logging=false;vector<int>out=sol;sort(out.begin(),out.end());return out;
 }
};


int main(int argc,char**argv){
 init_binom();Cell C=make_cell(21,4,7);
 if(argc<4){fprintf(stderr,"usage: pfast code canddump outfile --seed S --steps N --epsteps E --depth D --tenure T --noise P [--options]\n");return 2;}
 u64 seed=1;long long steps=1000000,epsteps=20000;int depth=12,tenure=12;double noise=0.02;long long refill=1000,anchorcap=0;
 int anchorqmin=5,anchorqmax=5,anchormean=0,anchsample=0;long long refiters=800,refend=1500;double eliteprob=0.0;int poolsize=0,perturb=4;int poolscore=0;double seedpair=0.0;int seedtarget=2;
 double pairprob=0.0;int pairmin=-1,pairtries=0;int candqmin=1,candqmax=7;int validate=0;int tieov=0;int refmode=0;
 string udump,stateout,everfile;long long umax=20000,umin=30;
 for(int i=4;i+1<argc;i+=2){
   string a=argv[i];
   if(a=="--seed")seed=strtoull(argv[i+1],0,10);
   else if(a=="--steps")steps=atoll(argv[i+1]);
   else if(a=="--epsteps")epsteps=atoll(argv[i+1]);
   else if(a=="--depth")depth=atoi(argv[i+1]);
   else if(a=="--tenure")tenure=atoll(argv[i+1]);
   else if(a=="--noise")noise=atof(argv[i+1]);
   else if(a=="--refill")refill=atoll(argv[i+1]);
   else if(a=="--refiters")refiters=atoll(argv[i+1]);
   else if(a=="--refend")refend=atoll(argv[i+1]);
   else if(a=="--anchorcap")anchorcap=atoll(argv[i+1]);
   else if(a=="--anchorqmin")anchorqmin=atoi(argv[i+1]);
   else if(a=="--anchorqmax")anchorqmax=atoi(argv[i+1]);
   else if(a=="--anchormean")anchormean=atoi(argv[i+1]);
   else if(a=="--anchsample")anchsample=atoi(argv[i+1]);
   else if(a=="--eliteprob")eliteprob=atof(argv[i+1]);
   else if(a=="--poolsize")poolsize=atoi(argv[i+1]);
   else if(a=="--perturb")perturb=atoi(argv[i+1]);
   else if(a=="--poolscore")poolscore=atoi(argv[i+1]);
   else if(a=="--seedpair")seedpair=atof(argv[i+1]);
   else if(a=="--seedtarget")seedtarget=atoi(argv[i+1]);
   else if(a=="--pairprob")pairprob=atof(argv[i+1]);
   else if(a=="--pairmin")pairmin=atoi(argv[i+1]);
   else if(a=="--pairtries")pairtries=atoi(argv[i+1]);
   else if(a=="--candqmin")candqmin=atoi(argv[i+1]);
   else if(a=="--candqmax")candqmax=atoi(argv[i+1]);
   else if(a=="--validate")validate=atoi(argv[i+1]);
   else if(a=="--tieov")tieov=atoi(argv[i+1]);
   else if(a=="--refmode")refmode=atoi(argv[i+1]);
   else if(a=="--udump")udump=argv[i+1];
   else if(a=="--umax")umax=atoll(argv[i+1]);
   else if(a=="--umin")umin=atoll(argv[i+1]);
   else if(a=="--stateout")stateout=argv[i+1];
   else if(a=="--everfile")everfile=argv[i+1];
   else{fprintf(stderr,"bad option %s\n",a.c_str());return 2;}
 }
 if((argc-4)%2){fprintf(stderr,"bad trailing options\n");return 2;}
 vector<u64> code;string er;if(!read_code(argv[1],C,code,er)||!check_code(C,code,er)){fprintf(stderr,"bad code\n");return 2;}
 sort(code.begin(),code.end());int M=code.size();
 ifstream cf(argv[2]);if(!cf){fprintf(stderr,"cannot open canddump\n");return 2;}
 vector<Cand> cs;string line;
 while(getline(cf,line)){
   if(line.empty()||line[0]=='#')continue;istringstream ss(line);string hx;int q;ss>>hx>>q;
   if(q<candqmin||q>candqmax||q<1||q>7)continue;
   Cand c;c.x=strtoull(hx.c_str(),0,16);c.q=q;for(int z=0;z<q;z++)ss>>c.id[z];
   cs.push_back(c);
 }
 int NC=cs.size();printf("M %d candidates %d qfilter %d..%d\n",M,NC,candqmin,candqmax);fflush(stdout);
 if(NC==0){fprintf(stderr,"no candidates\n");return 2;}
 // Hypergraph rows by shared 9-subsets, then explicit deduplicated adjacency.
 int NR=BIN[21][6];vector<vector<int>> rows(NR);
 for(int i=0;i<NC;i++)for_subsets(cs[i].x,6,[&](u64 s){rows[rank_word(s)].push_back(i);return true;});
 vector<vector<int>> adj(NC);long long rawpairs=0;
 for(auto&r:rows)if(r.size()>=2){
   for(int a=0;a+1<(int)r.size();a++)for(int b=a+1;b<(int)r.size();b++){
     adj[r[a]].push_back(r[b]);adj[r[b]].push_back(r[a]);rawpairs++;
   }
 }
 rows.clear();rows.shrink_to_fit();
 long long E=0,maxdeg=0;
 for(int i=0;i<NC;i++){sort(adj[i].begin(),adj[i].end());adj[i].erase(unique(adj[i].begin(),adj[i].end()),adj[i].end());E+=adj[i].size();maxdeg=max(maxdeg,(long long)adj[i].size());}
 E/=2;printf("graph E %lld mean %.1f maxdeg %lld rawpairs %lld\n",E,(double)E*2/NC,maxdeg,rawpairs);fflush(stdout);
 mt19937_64 rng(seed);
 vector<vector<int>> inv(M);long long incid=0;
 for(int c=0;c<NC;c++)for(int z=0;z<cs[c].q;z++){inv[cs[c].id[z]].push_back(c);incid++;}
 printf("incidences %lld meanperblocker %.1f\n",incid,(double)incid/M);fflush(stdout);
 vector<int> anchors;for(int i=0;i<NC;i++)if(cs[i].q>=anchorqmin&&cs[i].q<=anchorqmax)anchors.push_back(i);
 sort(anchors.begin(),anchors.end(),[&](int a,int b){
   double wa=0,wb=0;for(int z=0;z<cs[a].q;z++)wa+=inv[cs[a].id[z]].size();for(int z=0;z<cs[b].q;z++)wb+=inv[cs[b].id[z]].size();
   if(anchormean){wa/=cs[a].q;wb/=cs[b].q;}
   return wa>wb;
 });
 if(anchorcap>0&&anchorcap<(long long)anchors.size())anchors.resize(anchorcap);
 if(anchors.empty()){fprintf(stderr,"no anchors\n");return 2;}
 long long awmin=0,awmax=0;for(int z=0;z<cs[anchors[0]].q;z++)awmax+=inv[cs[anchors[0]].id[z]].size();
 for(int z=0;z<cs[anchors.back()].q;z++)awmin+=inv[cs[anchors.back()].id[z]].size();
 printf("anchors usable %zu weightrange %lld..%lld q %d..%d\n",anchors.size(),awmin,awmax,anchorqmin,anchorqmax);fflush(stdout);

 // ---------- incremental state ----------
 vector<unsigned char> inA(NC,0);vector<unsigned short> selnb(NC,0),covercnt(M,0);
 vector<unsigned char> ov(NC,0); // number of this candidate's incumbent blockers currently covered
 vector<int> A,pos(NC,-1),tabu(NC,0),Uvec,Upos(M,-1);long long Ucount=0;
 auto score=[&](){return (long long)A.size()-Ucount;};
 // Buckets indexed q*6+ov for active compatible overlapping candidates.
 vector<vector<int>> bvec(64);vector<int> bidof(NC,-1),bpos(NC,-1);
 auto keyof=[&](int q,int o)->int{int d=1-q+o;return tieov?d*10000+o*1000:d*10000;};
 vector<int> border;
 for(int q=1;q<=7;q++)for(int o=1;o<=q;o++)border.push_back(q*8+o);
 sort(border.begin(),border.end(),[&](int a,int b){return keyof(a/8,a%8)>keyof(b/8,b%8);});
 auto deactivate=[&](int c){
   int b=bidof[c];if(b<0)return;int p=bpos[c],l=bvec[b].back();bvec[b][p]=l;bpos[l]=p;bvec[b].pop_back();bidof[c]=-1;bpos[c]=-1;
 };
 auto activate=[&](int c,int b){
   if(bidof[c]>=0)deactivate(c);bidof[c]=b;bpos[c]=bvec[b].size();bvec[b].push_back(c);
 };
 auto refresh=[&](int c){
   int want=-1;
   if(!inA[c]&&selnb[c]==0&&ov[c]>0)want=cs[c].q*8+ov[c];
   if(want!=bidof[c]){if(want<0)deactivate(c);else activate(c,want);}
 };
 vector<int> affected,tstamp(NC,0);int curstamp=0;
 auto beginTxn=[&]{curstamp++;affected.clear();};
 auto touch=[&](int c){if(tstamp[c]!=curstamp){tstamp[c]=curstamp;affected.push_back(c);}};
 auto endTxn=[&]{for(int c:affected)refresh(c);affected.clear();};
 auto addcand=[&](int c){
   inA[c]=1;pos[c]=A.size();A.push_back(c);
   for(int v:adj[c]){selnb[v]++;touch(v);}
   for(int z=0;z<cs[c].q;z++){
     int b=cs[c].id[z];int old=covercnt[b]++;
     if(old==0){
       Ucount++;Upos[b]=Uvec.size();Uvec.push_back(b);
       for(int u:inv[b]){ov[u]++;touch(u);}
     }
   }
   touch(c);
 };
 auto remcand=[&](int c){
   int p=pos[c],l=A.back();A[p]=l;pos[l]=p;A.pop_back();pos[c]=-1;inA[c]=0;
   for(int v:adj[c]){selnb[v]--;touch(v);}
   for(int z=0;z<cs[c].q;z++){
     int b=cs[c].id[z];int old=covercnt[b]--;
     if(old==1){
       Ucount--;int pp=Upos[b],ll=Uvec.back();Uvec[pp]=ll;Upos[ll]=pp;Uvec.pop_back();Upos[b]=-1;
       for(int u:inv[b]){ov[u]--;touch(u);}
     }
   }
   touch(c);
 };
 auto clearstateTxn=[&]{while(!A.empty())remcand(A.back());};
 auto newblockers=[&](int c){int n=0;for(int z=0;z<cs[c].q;z++)if(covercnt[cs[c].id[z]]==0)n++;return n;};
 auto uniqueblockers=[&](int c){int n=0;for(int z=0;z<cs[c].q;z++)if(covercnt[cs[c].id[z]]==1)n++;return n;};
 auto conflict=[&](int a,int b)->bool{
   const auto &va=adj[a];return binary_search(va.begin(),va.end(),b);
 };
 auto validate_state=[&](long long atstep)->bool{
   // Expensive but thorough incremental-state audit; intended for periodic debugging only.
   vector<unsigned short> cc(M,0),sn(NC,0);vector<unsigned char> ov2(NC,0);long long uc=0;
   for(int c:A){
     if(!inA[c]){printf("VALIDATE inA mismatch step %lld\n",atstep);return false;}
     for(int v:adj[c])sn[v]++;
     for(int z=0;z<cs[c].q;z++)cc[cs[c].id[z]]++;
   }
   for(int b=0;b<M;b++)if(cc[b])uc++;
   if(uc!=Ucount){printf("VALIDATE Ucount %lld != %lld step %lld\n",Ucount,uc,atstep);return false;}
   for(int c=0;c<NC;c++){
     if(sn[c]!=selnb[c]){printf("VALIDATE selnb c%d %d != %d step %lld\n",c,selnb[c],sn[c],atstep);return false;}
     int oo=0;for(int z=0;z<cs[c].q;z++)if(cc[cs[c].id[z]])oo++;
     if(oo!=ov[c]){printf("VALIDATE ov c%d %d != %d step %lld\n",c,ov[c],oo,atstep);return false;}
     int want=-1;if(!inA[c]&&sn[c]==0&&oo>0)want=cs[c].q*8+oo;
     if(want!=bidof[c]){printf("VALIDATE bucket c%d want %d got %d step %lld\n",c,want,bidof[c],atstep);return false;}
   }
   for(int b=0;b<M;b++)if(cc[b]!=covercnt[b]){printf("VALIDATE cover b%d %d != %d step %lld\n",b,covercnt[b],cc[b],atstep);return false;}
   printf("VALIDATE ok step %lld A %zu U %lld score %lld\n",atstep,A.size(),Ucount,score());fflush(stdout);return true;
 };
 auto makeoutput=[&](const char*path){
   vector<char> rem(M,0);
   for(int b=0;b<M;b++)if(covercnt[b])rem[b]=1;
   vector<u64> out;for(int i=0;i<M;i++)if(!rem[i])out.push_back(code[i]);
   for(int c:A)out.push_back(cs[c].x);
   sort(out.begin(),out.end());string er2;
   if(!check_code(C,out,er2)){fprintf(stderr,"BUG invalid positive exchange: %s\n",er2.c_str());exit(5);}
   write_code(path,C,out,"pfast positive exchange seed "+to_string(seed));
 };
 auto write_state=[&](const string&path,long long now){
   if(path.empty())return;string tp=path+".tmp";FILE*f=fopen(tp.c_str(),"w");if(!f)return;
   vector<int> aa=A,uu=Uvec;sort(aa.begin(),aa.end());sort(uu.begin(),uu.end());
   fprintf(f,"step %lld score %lld A %zu",now,score(),aa.size());for(int x:aa)fprintf(f," %d",x);
   fprintf(f," U %zu",uu.size());for(int x:uu)fprintf(f," %d",x);fprintf(f,"\n");fclose(f);rename(tp.c_str(),path.c_str());
 };
 // Support refinement: maximum/heuristic independent set among candidates whose blockers are all covered.
 vector<int> lindex(NC,-1);long long bestmargin=-1000000,refines=0,adopts=0;
 auto support_refine=[&](long long rsteps){
   beginTxn();
   vector<int> sup;
   for(int b:Uvec)for(int c:inv[b]){
     bool ok=true;for(int z=0;z<cs[c].q;z++)if(!covercnt[cs[c].id[z]]){ok=false;break;}
     if(ok&&lindex[c]<0){lindex[c]=sup.size();sup.push_back(c);}
   }
   if(sup.empty()){endTxn();return;}
   vector<pair<int,int>> edges;
   for(int c:sup){
     int lc=lindex[c];
     for(int v:adj[c])if(v>c&&lindex[v]>=0)edges.push_back({lc,lindex[v]});
   }
   Graph gr=graph_from_edges((int)sup.size(),edges);
   vector<int> start;
   for(int c:A)if(lindex[c]>=0)start.push_back(lindex[c]);
   vector<int> I;{ILSB zgr(gr,rng,refmode);I=zgr.run(start,rsteps);}
   refines++;bestmargin=max(bestmargin,(long long)I.size()-Ucount);
   vector<int> ag=A,bg;sort(ag.begin(),ag.end());for(int li:I)bg.push_back(sup[li]);sort(bg.begin(),bg.end());
   bool differs=ag!=bg;
   if((int)I.size()>=(int)A.size()&&differs){
     clearstateTxn();
     for(int li:I)addcand(sup[li]);adopts++;
   }
   for(int c:sup)lindex[c]=-1;
   endTxn();
 };
 // Optional neutral-state dump.
 FILE*uf=nullptr;unordered_set<u64> useen;long long uwritten=0;
 if(!udump.empty()){uf=fopen(udump.c_str(),"w");if(!uf){fprintf(stderr,"cannot open udump\n");return 2;}}
 auto writeU=[&](long long now){
   if(!uf||uwritten>=umax||(long long)Uvec.size()<umin||score()!=0)return;
   vector<int> z=Uvec,aa=A;sort(z.begin(),z.end());sort(aa.begin(),aa.end());
   u64 h=1469598103934665603ULL;
   for(int v:z){h^=(u64)v+0x9e3779b97f4a7c15ULL;h*=1099511628211ULL;}
   h^=0x517cc1b727220a95ULL;h*=1099511628211ULL;
   for(int v:aa){h^=(u64)v+0x9e3779b97f4a7c15ULL;h*=1099511628211ULL;}
   if(useen.count(h))return;useen.insert(h);
   fprintf(uf,"step %lld U %zu",now,z.size());for(int v:z)fprintf(uf," %d",v);
   fprintf(uf," A %zu",aa.size());for(int v:aa)fprintf(uf," %d",v);fprintf(uf,"\n");fflush(uf);uwritten++;
 };
 long long maxseen=-1000000;int episodes=0;long long lastreport=0;long long step=0,epstart=1;
 auto positive_check=[&](long long now)->bool{
   if(score()>0){
     printf("RESULT positive score %lld A %zu U %lld step %lld episodes %d\n",score(),A.size(),Ucount,now,episodes);fflush(stdout);
     makeoutput(argv[3]);if(!stateout.empty())write_state(stateout,now);return true;
   }return false;
 };
 auto pickAdditionInfo=[&](long long now,int&outd,int&outkey,int&outn)->int{
   outd=-1000000;outkey=-1000000000;outn=0;
   long long cur=score();
   if(tieov==1){
     // Lexicographic overlap tie-break: buckets are already ordered by their distinct exact keys.
     for(int bid:border){
       auto &bv=bvec[bid];if(bv.empty())continue;
       int q=bid/8,o=bid%8;int d=1-q+o;int key=keyof(q,o);
       outn=bv.size();outd=d;outkey=key;
       int lim=(int)min<size_t>(24,bv.size()*2+1);
       for(int z=0;z<lim;z++){
         int c=bv[rng()%bv.size()];bool isTabu=tabu[c]>now;
         if(!isTabu||(cur+d>maxseen))return c;
       }
       for(int c:bv){bool isTabu=tabu[c]>now;if(!isTabu||(cur+d>maxseen))return c;}
     }
     return -1;
   }
   // Original pwalk3 rule: immediate prize delta only, with uniform random tie-breaks over all
   // candidate moves having that delta.  Several (q,overlap) buckets can share the same delta,
   // so first count them and then draw one uniform index across their concatenation.
   int bd=-1000000;
   for(int bid:border)if(!bvec[bid].empty()){int q=bid/8,o=bid%8;bd=max(bd,1-q+o);}
   if(bd==-1000000)return -1;
   long long total=0;
   for(int bid:border)if(!bvec[bid].empty()){int q=bid/8,o=bid%8;if(1-q+o==bd)total+=bvec[bid].size();}
   if(total<=0)return -1;
   outd=bd;outkey=bd*10000;outn=(int)min<long long>(total,2000000000LL);
   auto drawbest=[&]()->int{
     long long rr=rng()%total;int chosen=-1;
     for(int bid:border){
       if(bvec[bid].empty())continue;int q=bid/8,o=bid%8;if(1-q+o!=bd)continue;
       if(rr<(long long)bvec[bid].size()){chosen=bvec[bid][rr];break;}
       rr-=bvec[bid].size();
     }
     return chosen;
   };
   for(int attempt=0;attempt<32;attempt++){
     int chosen=drawbest();
     if(chosen>=0&&tieov==3){
       // Low-degree-biased tie exploitation.  The successful 58/57 benchmark additions were
       // strongly concentrated in the low-conflict-degree tail (mean percentile about 0.25).
       // Taking the minimum degree among four uniform same-delta samples approximates that tail
       // without changing the type-level addition/removal tie weights.
       for(int zz=0;zz<3;zz++){int alt=drawbest();if(alt>=0&&adj[alt].size()<adj[chosen].size())chosen=alt;}
     }
     if(chosen>=0){bool isTabu=tabu[chosen]>now;if(!isTabu||(cur+bd>maxseen))return chosen;}
   }
   // Rare all-tabu fallback: scan deterministically.  Tabu sets are tiny, so the bias is negligible.
   for(int bid:border){
     int q=bid/8,o=bid%8;if(1-q+o!=bd)continue;
     for(int c:bvec[bid]){bool isTabu=tabu[c]>now;if(!isTabu||(cur+bd>maxseen))return c;}
   }
   return -1;
 };
 auto pickAddition=[&](long long now)->int{int d,k,n;return pickAdditionInfo(now,d,k,n);};
 auto pickRemoval=[&](long long now,int&outd,int&outn)->int{
   int bestd=-1000000,bestc=-1;long long ties=0;
   for(int c:A){
     int d=-1+uniqueblockers(c);bool isTabu=tabu[c]>now;
     if(isTabu&&score()+d<=maxseen)continue;
     if(d>bestd){bestd=d;bestc=c;ties=1;}
     else if(d==bestd){ties++;if(rng()%ties==0)bestc=c;}
   }
   outd=bestd;outn=(int)ties;return bestc;
 };
 // Memetic neutral-state pool.  pwalk ordinarily restarts each dead episode from a single anchor,
 // discarding large dense blocker unions.  Here we remember diverse score-zero states and sometimes
 // restart from a slightly perturbed one, preserving most of a promising exchange core.
 vector<vector<int>> poolstates;vector<long long> poolU;vector<double> poolD;
 auto state_density=[&]{
   // Mean blocker coverage within the selected candidate set.  Positive-exchange cores are dense
   // in this incidence sense (the 58/57 benchmark had mean about 2.68), unlike loose filler plateaus.
   long long inc=0;for(int c:A)inc+=cs[c].q;
   return Ucount?(double)inc/(double)Ucount:0.0;
 };
 auto remember_neutral=[&]{
   if(poolsize<=0||score()!=0||A.empty())return;
   vector<int> z=A;double den=state_density();
   if((int)poolstates.size()<poolsize){poolstates.push_back(z);poolU.push_back(Ucount);poolD.push_back(den);return;}
   int mi=0;
   if(poolscore==1){
     // Replace the weakest density-first entry when the new one is clearly denser; otherwise
     // occasionally replace a random entry for diversity.  Size is only a secondary tie-break.
     double worst=1e100;for(int i=0;i<poolsize;i++){double key=poolD[i]+0.0001*poolU[i];if(key<worst){worst=key;mi=i;}}
     if(den+0.0001*Ucount>worst+0.03){poolstates[mi]=z;poolU[mi]=Ucount;poolD[mi]=den;return;}
   }else{
     long long mn=poolU[0];for(int i=1;i<poolsize;i++)if(poolU[i]<mn){mn=poolU[i];mi=i;}
     if(Ucount>mn+3){poolstates[mi]=z;poolU[mi]=Ucount;poolD[mi]=den;return;}
   }
   if((rng()%5)==0){int ii=rng()%poolsize;poolstates[ii]=z;poolU[ii]=Ucount;poolD[ii]=den;}
 };
 auto restart=[&](long long now){
   beginTxn();clearstateTxn();
   episodes++;epstart=now;
   bool usepool=eliteprob>0&&!poolstates.empty()&&(rng()/(double)UINT64_MAX)<eliteprob;
   if(usepool){
     int pi=rng()%poolstates.size();vector<int> ord=poolstates[pi];
     // random insertion order changes the RNG stream and later tie-breaking; the set itself is independent.
     for(int i=(int)ord.size()-1;i>0;i--){int j=rng()%(i+1);swap(ord[i],ord[j]);}
     for(int c:ord)if(!inA[c])addcand(c);
     int rp=1+(perturb>1?(int)(rng()%perturb):0);
     if(perturb>=20)rp=1+(int)(rng()%(perturb/2))+ (int)(rng()%(perturb/2)); // broader triangular 2..perturb-1-ish
     for(int z=0;z<rp&&!A.empty();z++){
       int c=A[rng()%A.size()];remcand(c);tabu[c]=now+tenure+(int)(rng()%max(1,tenure));
     }
     endTxn();return;
   }
   int a=-1;
   if(anchsample>0){
     double bw=-1;long long ntie=0;
     for(int zz=0;zz<anchsample;zz++){
       int r=anchors[rng()%anchors.size()];double w=0;
       for(int qz=0;qz<cs[r].q;qz++)w+=inv[cs[r].id[qz]].size();
       if(anchormean)w/=cs[r].q;
       if(w>bw){bw=w;a=r;ntie=1;}else if(w==bw){ntie++;if(rng()%ntie==0)a=r;}
     }
   }
   if(a<0)a=anchors[rng()%anchors.size()];
   addcand(a);tabu[a]=now+2;
   // Optionally seed a small mutually compatible incidence cluster instead of a lone anchor.
   // Greedy cluster seeds preserve the dense blocker-sharing motifs that make large positive trades possible.
   if(seedpair>0&&(rng()/(double)UINT64_MAX)<seedpair){
     for(int zz=1;zz<seedtarget;zz++){
       int best=-1,bestsh=0;long long bestw=-1,ties=0;
       // inverse-incidence neighborhoods of currently seeded candidates contain every candidate
       // sharing at least one incumbent blocker with the seed.
       vector<int> seedcopy=A;
       for(int sc0:seedcopy)for(int z=0;z<cs[sc0].q;z++)for(int d:inv[cs[sc0].id[z]]){
         if(inA[d]||selnb[d])continue;
         // count shared incumbent blockers with the whole seed; require compatibility through selnb above.
         int sh=0;for(int z2=0;z2<cs[d].q;z2++)for(int sa:seedcopy)for(int z3=0;z3<cs[sa].q;z3++)if(cs[d].id[z2]==cs[sa].id[z3])sh++;
         if(!sh)continue;
         long long ww=0;for(int z2=0;z2<cs[d].q;z2++)ww+=inv[cs[d].id[z2]].size();
         int key=sh*1000000+(int)min<long long>(ww,999999);
         if(key>bestsh*1000000+min<long long>(bestw,999999)){best=d;bestsh=sh;bestw=ww;ties=1;}
         else if(key==bestsh*1000000+min<long long>(bestw,999999)){ties++;if(rng()%ties==0)best=d;}
       }
       if(best<0)break;
       addcand(best);tabu[best]=now+2;
     }
   }
   endTxn();
 };
 auto try_pair=[&](long long now)->bool{
   if(pairprob<=0)return false;
   int c0=pickAddition(now);if(c0<0)return false;
   int bestd=-1000000,bestc=-1;long long ties=0;int bestshared=0,bestcov=0;
   int tries=pairtries>0?pairtries:1;
   for(int tr=0;tr<tries;tr++){
     int c=c0;
     if(tr){ // alternative starting candidates: random active bucket members
       int cnt=0;for(int bid:border)cnt+=bvec[bid].size();if(!cnt)break;
       int rr=rng()%cnt;c=-1;for(int bid:border){if(rr<(int)bvec[bid].size()){c=bvec[bid][rr];break;}rr-=bvec[bid].size();}
       if(c<0)continue;
     }
     // Candidates sharing at least one incumbent blocker with c.
     int markstamp=curstamp+1000000; // use a local hashless dedup array offset trick avoided; simple sort of small pool instead
     vector<int> pool;
     for(int z=0;z<cs[c].q;z++)for(int d:inv[cs[c].id[z]])pool.push_back(d);
     sort(pool.begin(),pool.end());pool.erase(unique(pool.begin(),pool.end()),pool.end());
     for(int d:pool){
       if(d==c||inA[d]||selnb[d]||tabu[d]>now)continue;
       if(conflict(c,d))continue;
       // distinct union of up to ten incumbent blockers
       int bs[14],bn=0;
       for(int z=0;z<cs[c].q;z++)bs[bn++]=cs[c].id[z];
       for(int z=0;z<cs[d].q;z++)bs[bn++]=cs[d].id[z];
       sort(bs,bs+bn);int un=0,shared=cs[c].q+cs[d].q,covered=0,newed=0;
       for(int z=0;z<bn;z++)if(z==0||bs[z]!=bs[z-1]){bs[un++]=bs[z];if(covercnt[bs[z]])covered++;else newed++;}
       shared-=un;int del=2-newed;
       if(del<pairmin)continue;
       int key=del*10000+shared*1000+covered;
       if(key>bestd){bestd=key;bestc=d;bestshared=shared;bestcov=covered;ties=1;c0=c;}
       else if(key==bestd){ties++;if(rng()%ties==0){bestc=d;bestshared=shared;bestcov=covered;c0=c;}}
     }
   }
   if(bestc<0)return false;
   beginTxn();addcand(c0);addcand(bestc);endTxn();
   tabu[c0]=now+tenure+(int)(rng()%max(1,tenure));tabu[bestc]=now+tenure+(int)(rng()%max(1,tenure));
   return true;
 };
 restart(1);
 long long prevmainscore=-1000000;
 auto tstart=chrono::steady_clock::now();
 for(step=1;step<=steps;step++){
   long long sc=score();
   if(positive_check(step))return 0;
   if(sc>maxseen)maxseen=sc;
   if(sc==0&&prevmainscore!=0)remember_neutral();
   prevmainscore=sc;
   if(uf&&sc==0)writeU(step);
   if(sc<-depth||step-epstart>=epsteps){
     if(refill>0)support_refine(refend);
     if(positive_check(step))return 0;
     restart(step);continue;
   }
   if(refill>0&&step%refill==0){
     support_refine(refiters);
     if(positive_check(step))return 0;
   }
   bool didpair=false;
   if(pairprob>0&&(rng()/(double)UINT64_MAX)<pairprob)didpair=try_pair(step);
   if(!didpair){
     int da=-1000000,akey=-1000000000,an=0,rn=0;
     int ca=pickAdditionInfo(step,da,akey,an);int addd=da;
     int cr=pickRemoval(step,da,rn);
     int bestc=-1;bool bestadd=true;int bestd=-1000000,bestkey=-1000000000;
     if(ca>=0){bestd=addd;bestkey=akey;bestc=ca;bestadd=true;}
     if(cr>=0&&da*10000>bestkey){bestd=da;bestkey=da*10000;bestc=cr;bestadd=false;}
     else if(cr>=0&&ca>=0&&da*10000==bestkey){
       // pwalk3 ties are uniform over individual moves, not fifty/fifty over move types.
       long long tot=(long long)max(1,an)+max(1,rn);
       if((long long)(rng()%tot)>=max(1,an)){bestd=da;bestkey=da*10000;bestc=cr;bestadd=false;}
     }
     // occasional random compatible addition anywhere in candidate space, including disjoint candidates
     if(noise>0&&(rng()/(double)UINT64_MAX)<noise){
       int bc=-1,tn=0;
       for(int z=0;z<24;z++){
         int c=rng()%NC;
         if(!inA[c]&&!selnb[c]&&tabu[c]<=step){tn++;if(rng()%tn==0)bc=c;}
       }
       if(bc>=0){bestc=bc;bestadd=true;bestd=1-newblockers(bc);}
     }
     if(bestc<0){restart(step);continue;}
     beginTxn();if(bestadd)addcand(bestc);else remcand(bestc);endTxn();
     tabu[bestc]=step+tenure+(int)(rng()%max(1,tenure));
   }
   if(validate&&(step%validate==0)){if(!validate_state(step))return 6;}
   if(step-lastreport>=100000){
     lastreport=step;auto tn=chrono::steady_clock::now();double sec=chrono::duration<double>(tn-tstart).count();
     printf("step %lld score %lld maxseen %lld A %zu U %lld episodes %d bestmargin %lld refines %lld adopts %lld pool %zu sps %.0f\n",step,score(),maxseen,A.size(),Ucount,episodes,bestmargin,refines,adopts,poolstates.size(),step/max(1e-9,sec));fflush(stdout);
     if(!stateout.empty())write_state(stateout,step);
   }
 }
 if(!stateout.empty())write_state(stateout,steps);
 if(uf)fclose(uf);
 if(!everfile.empty()){
   // Placeholder-compatible frequency dump: frequency of one means candidate is currently selected.
   // pfast does not use novelty frequencies; this file is only a checkpoint/debug artifact.
   FILE*ef=fopen(everfile.c_str(),"w");if(ef){for(int c:A)fprintf(ef,"%d 1\n",c);fclose(ef);}
 }
 printf("RESULT no positive maxseen %lld steps %lld episodes %d finalA %zu U %lld bestmargin %lld refines %lld adopts %lld\n",maxseen,steps,episodes,A.size(),Ucount,bestmargin,refines,adopts);
 return 0;
}
