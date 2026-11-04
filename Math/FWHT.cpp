// Fast Walsh-Hadamard Transform
//
// conv(a, b, op) devolve c com c[t] = soma de a[i] * b[j] para (i op j) == t
//
// O(N log N), N = menor potência de 2 >= max(|a|, |b|)
//
// fwht(a, op, inv) sozinha também é útil:
//   '|' direta -> f[mask] = soma de a[sub] para sub contido em mask (SOS DP)
//   '&' direta -> f[mask] = soma de a[sup] para sup contendo mask

// sem módulo
void fwht(vector<ll> &a, char op, bool inv) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) {
                ll &x = a[j], &y = a[j + len];
                if (op == '^') {
                    ll u = x, v = y;
                    x = u + v;
                    y = u - v;
                } else if (op == '|') {
                    if (!inv) y += x; 
                    else y -= x;
                } else {
                    if (!inv) x += y; 
                    else x -= y;
                }
            }
    if (op == '^' && inv) for (auto &v : a) v /= n;
}

vector<ll> conv(vector<ll> a, vector<ll> b, char op) {
    int n = 1;
    while (n < (int)max(a.size(), b.size())) n <<= 1;
    a.resize(n); b.resize(n);
    fwht(a, op, false);
    fwht(b, op, false);
    for (int i = 0; i < n; i++) a[i] *= b[i];
    fwht(a, op, true);
    return a;
}

// com módulo
const ll MOD = 998244353;

ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

void fwht_mod(vector<ll> &a, char op, bool inv) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1)
        for (int i = 0; i < n; i += 2 * len)
            for (int j = i; j < i + len; j++) {
                ll &x = a[j], &y = a[j + len];
                if (op == '^') {
                    ll u = x, v = y;
                    x = (u + v) % MOD;
                    y = (u - v + MOD) % MOD;
                } else if (op == '|') {
                    if (!inv) y = (y + x) % MOD; else y = (y - x + MOD) % MOD;
                } else {
                    if (!inv) x = (x + y) % MOD; else x = (x - y + MOD) % MOD;
                }
            }
    if (op == '^' && inv) {
        ll ni = pw(n, MOD - 2);
        for (auto &v : a) v = v * ni % MOD;
    }
}

// a e b devem ter valores já em [0, MOD)
vector<ll> conv_mod(vector<ll> a, vector<ll> b, char op) {
    int n = 1;
    while (n < (int)max(a.size(), b.size())) n <<= 1;
    a.resize(n); b.resize(n);
    fwht_mod(a, op, false);
    fwht_mod(b, op, false);
    for (int i = 0; i < n; i++) a[i] = a[i] * b[i] % MOD;
    fwht_mod(a, op, true);
    return a;
}

// Exemplo:
// Contar pares ordenados (i, j) com v[i]^v[j] == t, valores < 2^20:
//
//   vector<ll> cnt(1 << 20, 0);
//   for (int x : v) cnt[x]++;
//   vector<ll> res = conv(cnt, cnt, '^');
//   // res[0] -= n;          tira (i, i)
//   // res[t] /= 2;          ordenado -> não ordenado