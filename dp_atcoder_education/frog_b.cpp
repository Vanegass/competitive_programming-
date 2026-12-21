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

    int n,k;
    cin>>n>>k;

    vi arr(n+1);

    rep(i,1,n+1) cin>>arr[i]; //1-indexando

    vi dp(n+1);

    //dp[1] = 0;
    dp[2] = abs(arr[1] - arr[2]);

    rep(i,2,n+1){
        dp[i] = abs(arr[i] - arr[i-1]) + dp[i-1];

        for(int j = 2; j <= k; ++j){
            if(i <= j){
                break;
            }
            else{
                dp[i] = min(abs(arr[i] - arr[i-j]) + dp[i-j],dp[i]);
            }
        }
    }

    cout<<dp[n]<<'\n';


    return 0;
}