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

    int n;

    cin>>n;

    vi a(n+1),b(n+1),c(n+1);

    rep(i,1,n+1) cin>>a[i]>>b[i]>>c[i];

    vi dp_A(n+1),dp_B(n+1),dp_C(n+1);

    dp_A[1] = a[1];
    dp_B[1] = b[1];
    dp_C[1] = c[1];

    rep(i,2,n+1){
        dp_A[i] = a[i] + max(dp_B[i-1],dp_C[i-1]);
        dp_B[i] = b[i] + max(dp_A[i-1],dp_C[i-1]);
        dp_C[i] = c[i] + max(dp_A[i-1],dp_B[i-1]);
    }

    int ans = max({dp_A[n],dp_B[n],dp_C[n]});

    cout<<ans<<'\n';

    return 0;
}