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

static int bfs_seq(const string& start, size_t* total_nodes=nullptr){
    const string TARGET="ABCDEFGHIJKLMNO#";
    if(start==TARGET) return 0;
    if(!solvable4(start)) return -1;

    unordered_set<string> visited; visited.reserve(1<<20);
    queue<string> q; q.push(start); visited.insert(start);
    const int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
    size_t nodes=0;

    for(int depth=0; !q.empty(); ++depth){
        int sz=q.size();
        while(sz--){
            string s=q.front(); q.pop();
            if(s==TARGET){ if(total_nodes) *total_nodes=nodes; return depth; }
            int pos=s.find('#'); int r=pos/4, c=pos%4;
            for(int k=0;k<4;k++){
                int nr=r+dr[k], nc=c+dc[k];
                if(nr<0||nr>=4||nc<0||nc>=4) continue;
                int npos=nr*4+nc;
                string ns=s; swap(ns[pos], ns[npos]);
                nodes++;
                if(visited.insert(ns).second) q.push(move(ns));
            }
        }
    }
    if(total_nodes) *total_nodes=nodes;
    return -1;
}

static int bfs_parallel(const string& start, int threads, size_t* total_nodes=nullptr){
    const string TARGET="ABCDEFGHIJKLMNO#";
    if(start==TARGET) return 0;
    if(!solvable4(start)) return -1;

    unordered_set<string> visited; visited.reserve(1<<20);
    vector<string> frontier{start}; visited.insert(start);
    const int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
    size_t nodes=0;
    omp_set_num_threads(threads);

    for(int depth=0; !frontier.empty(); ++depth){
        bool found=false;
        vector<string> next_frontier; next_frontier.reserve(frontier.size()*2);
        int F=(int)frontier.size();

        #pragma omp parallel
        {
            vector<string> local_new; local_new.reserve(128);
            bool local_found=false;
            size_t local_nodes=0;

            #pragma omp for schedule(static)
            for(int i=0;i<F;i++){
                const string& s=frontier[i];
                if(s==TARGET){ local_found=true; continue; }
                int pos=s.find('#'); int r=pos/4, c=pos%4;
                for(int k=0;k<4;k++){
                    int nr=r+dr[k], nc=c+dc[k];
                    if(nr<0||nr>=4||nc<0||nc>=4) continue;
                    int npos=nr*4+nc;
                    string ns=s; swap(ns[pos], ns[npos]);
                    local_new.push_back(move(ns));
                    local_nodes++;
                }
            }

            #pragma omp atomic
            nodes += local_nodes;

            #pragma omp critical
            {
                if(local_found) found=true;
                for(string& ns : local_new){
                    if(visited.insert(ns).second) next_frontier.push_back(move(ns));
                }
            }
        }

        if(found){ if(total_nodes) *total_nodes=nodes; return depth; }
        frontier.swap(next_frontier);
    }
    if(total_nodes) *total_nodes=nodes;
    return -1;
}

static long long now_ms(){
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

int main(int argc, char** argv){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<string> puzzles;
    if(argc>=2){
        ifstream in(argv[1]);
        string s; while(in>>s) puzzles.push_back(s);
    }else{
        string s; while(cin>>s) puzzles.push_back(s);
    }
    if(puzzles.empty()) return 0;

    vector<int> ths={1,2,4,8};

    auto avg_ms_seq = [&](const string& p)->double{
        const long long target=200; // ms acumulados deseados
        int reps=1; double total=0.0;
        do{
            auto t0=now_ms();
            for(int i=0;i<reps;i++) bfs_seq(p,nullptr);
            auto t1=now_ms();
            total = double(t1-t0);
            if(total<target) reps*=2;
        }while(total<target && reps<=1<<20);
        return total/reps;
    };

    auto avg_ms_par = [&](const string& p, int threads)->double{
        const long long target=200;
        int reps=1; double total=0.0;
        do{
            auto t0=now_ms();
            for(int i=0;i<reps;i++) bfs_parallel(p,threads,nullptr);
            auto t1=now_ms();
            total = double(t1-t0);
            if(total<target) reps*=2;
        }while(total<target && reps<=1<<20);
        return total/reps;
    };

    ofstream out("tarea9_metrics.csv");
    auto print_hdr=[&](ostream& os){ os<<"puzzle,threads,time_ms,cost,baseline_ms,speedup,efficiency,total_nodes\n"; };
    print_hdr(cout); print_hdr(out);

    for(const string& p : puzzles){
        double base_ms = avg_ms_seq(p);

        for(int t : ths){
            size_t nodes_par=0;
            int cost=bfs_parallel(p,t,&nodes_par);
            double ms = avg_ms_par(p,t);
            double speedup = (ms>0 && base_ms>0)? (base_ms/ms) : 0.0;
            double eff = (t>0)? (speedup/t) : 0.0;

            cout<<p<<","<<t<<","<<ms<<","<<cost<<","<<base_ms<<","<<speedup<<","<<eff<<","<<nodes_par<<"\n";
            out <<p<<","<<t<<","<<ms<<","<<cost<<","<<base_ms<<","<<speedup<<","<<eff<<","<<nodes_par<<"\n";
        }
    }
    return 0;
}
