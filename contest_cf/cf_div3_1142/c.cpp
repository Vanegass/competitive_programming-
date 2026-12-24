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
        int n,s;

        cin>>n>>s;

        vector<ll> arr;

        for(int i = 1; i <= n; ++i){
            arr.pb(i);
        }

        ll acum = (1LL * n * (n+1))/2;
        ll falta = s - acum;

        ll repartir = falta / n;
        ll sobra = falta % n;

        for(int i = 0; i < n; i++){
            arr[i] += repartir;
        }

        for(int i = n-1; i >= n-sobra; --i){
            arr[i]++;
        }

        if(acum>s){
            cout<<-1<<'\n';

        }
        else{

            for(auto x: arr){
                cout<<x<<' ';
            }
            cout<<'\n';
        }

       
    }

    return 0;
}