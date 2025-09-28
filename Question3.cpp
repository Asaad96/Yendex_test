// C. Обогащение контекста
// Не решена
// Ограничение времени	1 секунда
// Ограничение памяти	256 Мб
// Ввод	стандартный ввод или input.txt
// Вывод	стандартный вывод или output.txt
// Пользователи последних больших языковых моделей начали сталкиваться с проблемой - модель, сохраняя контекст в виде слов, может потреблять слишком много ресурсов. Конечно, эту проблему можно решить, найдя лучшее оборудование, но исследователи задались вопросом: а как сжать контекст, не потеряв точности? Ответ, к которому они пришли - объединять в один контекст вопросы пользователя, пересекающиеся хотя бы по одному слову. В качестве наглядных метрик они выбрали количество таких различных контекстов после всех запросов и размер (в уникальных словах) наибольшего из них. Например, если запросы пользователя - это "first prompt" и "second prompt", то они объединяются в один контекст размера 3, состоящий из слов "first", "second" и "prompt". Помогите исследователям придумать эффективный алгоритм сжатия контекста.

// Формат ввода
// В первой строке вводится число 
// N
// N (
// 1
// ≤
// N
// ≤
// 1000
// 1≤N≤1000) - количество запросов от пользователя. Каждый запрос состоит из двух строк: на первой дано число 
// M
// i
// M 
// i
// ​
//   (
// 1
// ≤
// M
// i
// ≤
// 1000
// 1≤M 
// i
// ​
//  ≤1000) - количество слов в 
// i
// i-м запросе, а вторая строка - это сам запрос: 
// M
// i
// M 
// i
// ​
//   слов из строчных английских букв длины от 
// 1
// 1 до 
// 10
// 10, разделенных пробелом.

// Формат вывода
// В одной строке выведите два числа через пробел - кол-во контекстов и размер (в словах) самого большого из них.

// Пример 1
// Ввод
// Вывод
// 3
// 4
// a four word prompt
// 2
// small prompt
// 5
// unique line with five words
// 2 5
// Пример 2
// Ввод
// Вывод
// 1
// 1
// a
// 1 1
// Пример 3
// Ввод
// Вывод
// 2
// 2
// a b
// 2
// b c
// 1 3



#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <numeric>
#include <algorithm>
using namespace std;

struct DSU {
    vector<int> parent, size;
    DSU(int n) : parent(n), size(n,1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int x, int y) {
        x = find(x); y = find(y);
        if (x == y) return;
        if (size[x] < size[y]) swap(x, y);
        parent[y] = x;
        size[x] += size[y];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<unordered_set<string>> queries(N);
    unordered_map<string, int> word_to_query;

    for (int i = 0; i < N; i++) {
        int M;
        cin >> M;
        for (int j = 0; j < M; j++) {
            string word;
            cin >> word;
            queries[i].insert(word);
        }
    }

    DSU dsu(N);

    for (int i = 0; i < N; i++) {
        for (const auto &word : queries[i]) {
            if (word_to_query.count(word)) {
                dsu.unite(i, word_to_query[word]);
            } else {
                word_to_query[word] = i;
            }
        }
    }

    unordered_map<int, unordered_set<string>> context_words;

    for (int i = 0; i < N; i++) {
        int root = dsu.find(i);
        context_words[root].insert(queries[i].begin(), queries[i].end());
    }

    int num_contexts = context_words.size();
    int max_size = 0;
    for (auto &p : context_words) {
        max_size = max(max_size, (int)p.second.size());
    }

    cout << num_contexts << " " << max_size << "\n";
    return 0;
}
