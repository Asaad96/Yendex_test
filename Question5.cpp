// В одной из компаний построили сеть датацентров, некоторые из которых соединены друг с другом кабелями по которым они обмениваются информацией. Если два датацентра не соединены в сети напрямую, то они могут посылать сообщения друг-другу через промежуточные датацентры с которыми есть соединения.

// После обрывов некоторых кабелей в компании озаботились отказоустойчивостью своей инфраструктуры и решили сделать так чтобы при любом одиночном обрыве кабеля сеть не теряла связности, то есть два любых датацентра все еще могли посылать друг другу сообщения.

// Компания наняла вас чтобы вы решили эту проблему: вы можете соединять кабелем любые два датацентра которые не были соединены, но количество новых соединений должно быть минимальным так как ресурсы компании ограничены. При этом гарантируется что уже существующая сеть связна и кратных ребер в ней нет.

// Формат ввода
// В первой строке заданы через пробел два числа: 
// n
// n 
// (
// 3
// ≤
// n
// ≤
// 1
// 0
// 5
// )
// (3≤n≤10 
// 5
//  ) — количество датацентров (пронумерованы с единицы) и 
// k
// k 
// (
// n
// −
// 1
// ≤
// k
// ≤
// 1
// 0
// 5
// )
// (n−1≤k≤10 
// 5
//  ) — количество соединений датацентров.

// В следующих 
// k
// k строках перечислены соединения: два числа 
// i
// i и 
// j
// j через пробел — это значит что датацентры под номерами 
// i
// i и 
// j
// j соединены кабелем.

// Формат вывода
// В первой строке выведите число 
// m
// m — минимальное количество новых соединений которые нужно сделать чтобы при любом однократном обрыве сеть оставалась связной. В следующих 
// m
// m строках выведите пары чисел разделенных пробелом — номера датацентров которые нужно соединить друг с другом кабелем.





#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

const int MAXN = 100005;
vector<int> g[MAXN];
int tin[MAXN], low[MAXN], timer;
bool visited[MAXN];
vector<pair<int,int>> bridges;

void dfs(int v, int p) {
    visited[v] = true;
    tin[v] = low[v] = ++timer;
    for (int to : g[v]) {
        if (to == p) continue;
        if (visited[to]) {
            low[v] = min(low[v], tin[to]);
        } else {
            dfs(to, v);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v]) bridges.push_back({v,to});
        }
    }
}

int comp[MAXN];
bool used[MAXN];

void assign_component(int v, int c) {
    comp[v] = c;
    used[v] = true;
    for (int to : g[v]) {
        if (used[to]) continue;
        // تحقق سريع من الجسر
        bool is_bridge = false;
        for (auto &br : bridges) {
            if ((br.first == v && br.second == to) || (br.first == to && br.second == v)) {
                is_bridge = true;
                break;
            }
        }
        if (!is_bridge) assign_component(to, c);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    for (int i = 0; i < k; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    memset(visited, 0, sizeof(visited));
    timer = 0;
    dfs(1, -1);

    memset(used, 0, sizeof(used));
    int c = 0;
    for (int i = 1; i <= n; i++) if (!used[i]) assign_component(i, ++c);

    vector<int> deg(c+1, 0);
    for (auto &br : bridges) {
        int u = comp[br.first];
        int v = comp[br.second];
        deg[u]++;
        deg[v]++;
    }

    vector<int> leaves;
    for (int i = 1; i <= c; i++) if (deg[i] == 1) leaves.push_back(i);

    int m = (leaves.size() + 1)/2;
    cout << m << "\n";
    for (int i = 0; i < leaves.size()/2; i++) {
        cout << leaves[i] << " " << leaves[i + leaves.size()/2] << "\n";
    }
    if (leaves.size()%2==1) cout << leaves[0] << " " << leaves.back() << "\n";

    return 0;
}
