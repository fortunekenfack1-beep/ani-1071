
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n ;
    if (!(cin >> n)) return 0;

    vector<long long> mouvA(n), mouvB(n) ;

    for (int i = 0; i < n; ++i) cin >> mouvA[i] >> mouvB[i];

    long long bruit;
    cin >> bruit;

    long long a = 0, b = 0;
    int premiere = 0;
    int identiques = 0;

    for (int t = 1; t <= n; ++t) {
        a += mouvA[t - 1];
        b += mouvB[t - 1] + bruit;

        bool ok = (a == b);
        if (ok) {
            ++identiques;
        } else if (premiere == 0) {
            premiere = t;
        }

        cout << t << " " << a << " " << b << " " << (ok ? "ok" : "divergence") << "\n";
    }

    cout << "PREMIERE DIVERGENCE " << premiere << "\n";
    cout << "TOURS IDENTIQUES " << identiques << "\n";
    cout << "VERDICT " << (identiques == n ? "DETERMINISTE" : "ROMPU") << "\n";
    return 0;
}



