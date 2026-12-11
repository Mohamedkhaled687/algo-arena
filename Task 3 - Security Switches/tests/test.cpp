#define TASK3_TEST
#include "../security_switches.cpp"
#include <cassert>
#include <queue>
/* Verifies the correctness of the solution, ensures that every toggle
   is legal, and confirms the minimum number of moves using BFS
   as an independent verification method. */

int main() {
    for (int n=0;n<=12;n++) {
        int start=(1<<n)-1, s=start;
        auto r=turnOffSwitches(n);
       // Legality
        for(int i:r.second) {
            int b=n-i;   // bit position of switch i (the rightmost switch is bit 0)
            assert(b==0 || (s & ((1<<b)-1))==(1<<(b-1)));
            s ^= 1<<b;
        }

        assert(s==0);  // Correctness

        // Optimality using BFS
        vector<int> d(1<<n,-1); queue<int> q; q.push(start); d[start]=0;
        while(!q.empty()) { int u=q.front(); q.pop();
            for(int b=0;b<n;b++) if(b==0 || (u&((1<<b)-1))==(1<<(b-1))) {
                int v=u^(1<<b); if(d[v]<0) {d[v]=d[u]+1;q.push(v);}
            }
        }
        assert(r.first==d[0]);
    }
    cout << "PASS: legality, final state and BFS optimality for n=0..12\n";
}
