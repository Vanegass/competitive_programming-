#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using vi = vector<int>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vpii = vector<pii>;

#define pb push_back
#define all(x) (x).begin(), (x).end()
#define allr(x) (x).rbegin(), (x).rend()
#define rep(i, a, b) for (int i = (a); i < (b); ++i)


int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;

    cin>>t;

    while(t--){
        string s;

        cin>>s;

        long long ans = 1;
        bool ok = true;

        for (int i = (int)s.size() - 1; i >= 0; --i) {
            if (s[i] == 'L') {
                if (ans == 1) {
                    ok = false;
                    break;
                }
                ans++;
            } else {
                ans = 2 * ans + 1;
            }
        }

        cout << (ok ? ans : -1) << '\n';
        }


    return 0;
}