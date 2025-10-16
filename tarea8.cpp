#include <bits/stdc++.h>
#include <omp.h>
using namespace std;

static bool solvable4(const string& s){
    string t="ABCDEFGHIJKLMNO#";
    unordered_map<char,int> rk; int r=1; for(char c: t) if(c!='#') rk[c]=r++;
    vector<int> a; a.reserve(15);
    for(char c: s) if(c!='#') a.push_back(rk[c]);
    long long inv=0; for(int i=0;i<15;i++) for(int j=i+1;j<15;j++) if(a[i]>a[j]) ++inv;
    int row_from_bottom = 4 - (int)(s.find('#')/4);
    return (row_from_bottom%2==0) ? (inv%2==1) : (inv%2==0);
}

int parallel_bfs_omp(const string& start){
    const string TARGET="ABCDEFGHIJKLMNO#";
    if(start==TARGET) return 0;
    if(!solvable4(start)) return -1;

    unordered_set<string> visited;
    visited.reserve(1<<20);
    vector<string> frontier{start};
    visited.insert(start);

    const int dr[4]={-1,1,0,0};
    const int dc[4]={0,0,-1,1};

    for(int depth=0; !frontier.empty(); ++depth){
        bool found=false;
        vector<string> next_frontier;
        next_frontier.reserve(frontier.size()*2);
        int F=(int)frontier.size();

        #pragma omp parallel
        {
            vector<string> local_new;
            local_new.reserve(64);
            bool local_found=false;

            #pragma omp for schedule(static)
            for(int idx=0; idx<F; ++idx){
                const string& s=frontier[idx];
                if(s==TARGET){ local_found=true; continue; }
                int pos=(int)s.find('#');
                int r=pos/4, c=pos%4;
                for(int k=0;k<4;k++){
                    int nr=r+dr[k], nc=c+dc[k];
                    if(nr<0||nr>=4||nc<0||nc>=4) continue;
                    int npos=nr*4+nc;
                    string ns=s;
                    swap(ns[pos], ns[npos]);
                    local_new.push_back(move(ns));
                }
            }

            #pragma omp critical
            {
                if(local_found) found=true;
                for(string& ns: local_new){
                    if(visited.insert(ns).second) next_frontier.push_back(move(ns));
                }
            }
        }

        if(found) return depth;
        frontier.swap(next_frontier);
    }
    return -1;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string start;
    if(!(cin>>start)) return 0;
    cout<<parallel_bfs_omp(start)<<"\n";
    return 0;
}
