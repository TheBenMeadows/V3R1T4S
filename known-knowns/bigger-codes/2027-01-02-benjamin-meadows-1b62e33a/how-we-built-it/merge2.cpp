// merge2: exact maximum independent set of the union of two valid constant-weight codes.
// Because each input code is internally conflict-free, the union conflict graph (with input copies as vertices)
// is bipartite. Uses Hopcroft-Karp and König's theorem; deterministic.
// usage: merge2 n d w codeA codeB out
#include "cwlib.hpp"
#include <queue>

struct HK {
    int nl,nr; vector<vector<int>> adj; vector<int> pl,pr,dist;
    HK(int nl,int nr):nl(nl),nr(nr),adj(nl),pl(nl,-1),pr(nr,-1),dist(nl){}
    bool bfs(){
        queue<int> q;
        for(int i=0;i<nl;i++){if(pl[i]<0){dist[i]=0;q.push(i);}else dist[i]=-1;}
        bool open=false;
        while(!q.empty()){
            int u=q.front();q.pop();
            for(int v:adj[u]){
                int w=pr[v];
                if(w<0)open=true;
                else if(dist[w]<0){dist[w]=dist[u]+1;q.push(w);}
            }
        }
        return open;
    }
    bool dfs(int u){
        for(int v:adj[u]){
            int w=pr[v];
            if(w<0||(dist[w]==dist[u]+1&&dfs(w))){pl[u]=v;pr[v]=u;return true;}
        }
        dist[u]=-1;return false;
    }
    int matching(){
        int m=0;
        while(bfs())for(int i=0;i<nl;i++)if(pl[i]<0&&dfs(i))m++;
        return m;
    }
};

int main(int argc,char**argv){
    init_binom();
    if(argc!=7){fprintf(stderr,"usage: merge2 n d w codeA codeB out\n");return 2;}
    Cell C=make_cell(atoi(argv[1]),atoi(argv[2]),atoi(argv[3]));
    vector<u64> A,B; string err;
    if(!read_code(argv[4],C,A,err)||!check_code(C,A,err)){printf("INVALID A %s\n",err.c_str());return 3;}
    if(!read_code(argv[5],C,B,err)||!check_code(C,B,err)){printf("INVALID B %s\n",err.c_str());return 3;}
    sort(A.begin(),A.end());sort(B.begin(),B.end());
    HK hk(A.size(),B.size());
    long long e=0;
    for(int i=0;i<(int)A.size();i++)for(int j=0;j<(int)B.size();j++)
        if(pc(A[i]&B[j])>=C.t){hk.adj[i].push_back(j);e++;}
    int mat=hk.matching();
    printf("A %zu B %zu cross-edges %lld matching %d MIS %zu gain-over-A %+d\n",
           A.size(),B.size(),e,mat,A.size()+B.size()-mat,(int)B.size()-mat);fflush(stdout);
    // Alternating reachability from unmatched left vertices: unmatched edges L->R, matched edges R->L.
    vector<char> zl(A.size(),0),zr(B.size(),0);
    {
        vector<vector<int>> radj(B.size());
        for(int i=0;i<(int)A.size();i++)for(int j:hk.adj[i])radj[j].push_back(i);
        queue<pair<int,int>> q; // side 0=L,1=R
        for(int i=0;i<(int)A.size();i++)if(hk.pl[i]<0&&!zl[i]){zl[i]=1;q.push({0,i});}
        while(!q.empty()){
            auto [side,u]=q.front();q.pop();
            if(side==0){
                for(int v:hk.adj[u])if(hk.pl[u]!=v&&!zr[v]){zr[v]=1;q.push({1,v});}
            }else{
                int w=hk.pr[u];
                if(w>=0&&!zl[w]){zl[w]=1;q.push({0,w});}
            }
        }
    }
    vector<u64> out;
    // independent set: reachable left vertices plus unreachable right vertices
    for(int i=0;i<(int)A.size();i++)if(zl[i])out.push_back(A[i]);
    for(int j=0;j<(int)B.size();j++)if(!zr[j])out.push_back(B[j]);
    sort(out.begin(),out.end());
    out.erase(unique(out.begin(),out.end()),out.end());
    if(!check_code(C,out,err)){printf("BUG output invalid: %s\n",err.c_str());return 5;}
    // The copy-level MIS size may contain at most one copy of duplicates; dedup must agree because identical copies conflict.
    printf("selected words %zu (copy-level expected %zu)\n",out.size(),A.size()+B.size()-mat);
    string hdr=string("merge2 ")+argv[1]+" "+argv[2]+" "+argv[3]+" <A> <B> <out>";
    if(!write_code(argv[6],C,out,hdr+" | M="+to_string(out.size()))){printf("ERROR write\n");return 6;}
    printf("RESULT M %zu\n",out.size());
    return 0;
}
