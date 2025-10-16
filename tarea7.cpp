#include <bits/stdc++.h>
using namespace std;

struct Node{ int f,g; string s; };
struct Cmp{ bool operator()(const Node&a,const Node&b)const{return a.f>b.f;} };

static inline int h1(const string& s, const string& target){
    int c=0; for(size_t i=0;i<s.size();++i) if(s[i]!='#' && s[i]!=target[i]) ++c; return c;
}
static inline int h2(const string& s, const unordered_map<char,int>& goalPos, int N){
    int sum=0;
    for(int i=0;i<(int)s.size();++i){
        char ch=s[i]; if(ch=='#') continue;
        int gi=goalPos.at(ch);
        int r1=i/N,c1=i%N, r2=gi/N,c2=gi%N;
        sum+=abs(r1-r2)+abs(c1-c2);
    }
    return sum;
}

static bool isSolvable(int N, const string& start, const string& target){
    unordered_map<char,int> rank;
    int r=1;
    for(char ch: target) if(ch!='#') rank[ch]=r++;
    vector<int> a;
    a.reserve(N*N-1);
    for(char ch: start) if(ch!='#') a.push_back(rank[ch]);

    long long inv=0;
    for(size_t i=0;i<a.size();++i)
        for(size_t j=i+1;j<a.size();++j)
            if(a[i]>a[j]) ++inv;

    int blank = start.find('#');
    int row_from_bottom = N - (blank / N);

    if(N%2==1) return (inv%2==0);
    return (row_from_bottom%2==0) ? (inv%2==1) : (inv%2==0);
}

int aStarGeneral(int N, string start, bool useH2){
    string tiles; tiles.reserve(start.size());
    for(char ch: start) if(ch!='#') tiles.push_back(ch);
    sort(tiles.begin(), tiles.end());
    string target; target.reserve(start.size());
    for(int i=0;i<N*N-1;++i) target.push_back(tiles[i]);
    target.push_back('#');

    if(start==target) return 0;
    if(!isSolvable(N,start,target)) return -1;

    unordered_map<char,int> goalPos;
    for(int i=0;i<(int)target.size();++i) if(target[i]!='#') goalPos[target[i]]=i;

    auto H = [&](const string& s)->int{
        return useH2 ? h2(s, goalPos, N) : h1(s, target);
    };

    priority_queue<Node, vector<Node>, Cmp> pq;
    unordered_map<string,int> gscore;

    gscore[start]=0;
    pq.push({H(start),0,start});

    const int dr[4]={-1,1,0,0};
    const int dc[4]={0,0,-1,1};

    while(!pq.empty()){
        auto cur=pq.top(); pq.pop();
        const string& s=cur.s; int g=cur.g;
        if(s==target) return g;
        auto itg=gscore.find(s);
        if(itg!=gscore.end() && g>itg->second) continue;

        int pos = s.find('#'); int r=pos/N, c=pos%N;
        for(int k=0;k<4;++k){
            int nr=r+dr[k], nc=c+dc[k];
            if(nr<0||nr>=N||nc<0||nc>=N) continue;
            int npos=nr*N+nc;
            string ns=s; swap(ns[pos], ns[npos]);
            int ng=g+1;
            auto it=gscore.find(ns);
            if(it==gscore.end() || ng<it->second){
                gscore[ns]=ng;
                pq.push({ng+H(ns), ng, ns});
            }
        }
    }
    return -1;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; string start, mode="H2";
    if(!(cin>>N)) return 0;
    if(!(cin>>start)) return 0;
    if(cin.peek()!=EOF) cin>>mode;
    bool useH2 = (mode=="H2");
    cout<<aStarGeneral(N, start, useH2)<<'\n';
    return 0;
}