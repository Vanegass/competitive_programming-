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

    int t,n;

    cin>>t;

    while(t--){
        cin>>n;

        //buscamos el maximo y vemos si esta al inicio al final -> max-1
        //si esta en mitad del arreglo, max - 2
        //sort(all(arr));
        vi arr(n);

        rep(i,0,n) cin>>arr[i];

        int ma = -1;
        for(auto x: arr){
            ma = max(ma,x);
        }
        //cout<<ma<<'\n';

        cout<< (((arr[0] == ma || arr[n-1] == ma)) ? (ma - 1) : (ma - 2));
        cout<<'\n';
    }


    return 0;
}