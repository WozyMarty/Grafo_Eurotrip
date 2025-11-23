#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <algorithm>
#include <set>
#include <limits>
using namespace std;

enum Transport { TREM, AVIAO };

struct Edge {
    int to;
    double cost, dist, time;
    Transport mode;
};

class Graph {
public:
    int n;
    vector<string> names;
    vector<vector<Edge>> adj;

    Graph() {
        n = 7;

        names = {
            "Sao_Paulo", // 0
            "Portugal",  // 1
            "Espanha",   // 2
            "Franca",    // 3
            "Italia",    // 4
            "Alemanha",  // 5
            "Holanda"    // 6
        };

        adj.resize(n);

        // ================================
        // ARESTAS ATUAIS + ADICIONADAS
        // Mistura: Brasil -> Europa = AVIAO, Europa -> Europa = TREM
        // ================================

        // São Paulo -> Europa (AVIAO) - custos aproximados realistas (one-way economy)
        addEdge(0,1, 700, 7900, 10.5, AVIAO); // São Paulo - Portugal (Lisboa)
        addEdge(0,2, 750, 8100, 11.0, AVIAO); // São Paulo - Espanha (Madrid)
        addEdge(0,3, 800, 9400, 11.5, AVIAO); // São Paulo - França (Paris)
        addEdge(0,4, 850, 9800, 12.0, AVIAO); // São Paulo - Itália (Roma)
        addEdge(0,5, 900,10000, 12.5, AVIAO); // São Paulo - Alemanha (Frankfurt)
        addEdge(0,6, 950,10200, 12.8, AVIAO); // São Paulo - Holanda (Amsterdã)

        // Dentro da Europa (TREM) - custos médios de bilhetes interurbanos
        addEdge(1,2,  60,  600,  1.0, TREM); // Portugal - Espanha (ex: Lisboa-Madrid)
        addEdge(2,3,  80,  900,  1.5, TREM); // Espanha - França (ex: Madrid-Barcelona -> França)
        addEdge(3,4,  90, 1100,  2.0, TREM); // França - Itália (Paris-Rome tipo conexão)
        addEdge(3,5, 100,  800,  1.7, TREM); // França - Alemanha (Paris-Frankfurt)
        addEdge(5,6,  80,  450,  1.2, TREM); // Alemanha - Holanda (Frankfurt-Amsterdam)
        addEdge(4,6, 110, 1000,  2.1, TREM); // Itália - Holanda (Roma-Amsterdam)

        // Novas arestas (TREM) para maior conectividade na Europa
        addEdge(1,3,  70,  700,  1.3, TREM); // Portugal - França
        addEdge(2,4,  85,  950,  1.8, TREM); // Espanha - Itália
        addEdge(3,6,  95,  850,  1.6, TREM); // França - Holanda
        addEdge(5,4,  90,  980,  1.9, TREM); // Alemanha - Itália
    }

    void addEdge(int u, int v, double c, double d, double t, Transport m = TREM) {
        adj[u].push_back({v, c, d, t, m});
        adj[v].push_back({u, c, d, t, m});
    }

    // --------------------------
    // MATRIZ DE CUSTOS
    // --------------------------
    void printMatrixCost() {
        cout << "\nMATRIZ DE CUSTOS (USD):\n\n";
        vector<vector<double>> M(n, vector<double>(n, 0));

        for(int u=0; u<n; u++){
            for(size_t i=0;i<adj[u].size();i++){
                int v = adj[u][i].to;
                M[u][v] = adj[u][i].cost;
            }
        }

        cout << "            ";
        for(int i=0;i<n;i++) cout << setw(12) << names[i];
        cout << "\n";

        for(int i=0;i<n;i++){
            cout << setw(12) << names[i];
            for(int j=0;j<n;j++){
                if(M[i][j] == 0) cout << setw(12) << "-";
                else cout << setw(12) << M[i][j];
            }
            cout << "\n";
        }
    }

    // --------------------------
    // MATRIZ DE DISTÂNCIAS
    // --------------------------
    void printMatrixDist() {
        cout << "\nMATRIZ DE DISTANCIAS (km):\n\n";
        vector<vector<double>> M(n, vector<double>(n, 0));

        for(int u=0; u<n; u++){
            for(size_t i=0;i<adj[u].size();i++){
                int v = adj[u][i].to;
                M[u][v] = adj[u][i].dist;
            }
        }

        cout << "            ";
        for(int i=0;i<n;i++) cout << setw(12) << names[i];
        cout << "\n";

        for(int i=0;i<n;i++){
            cout << setw(12) << names[i];
            for(int j=0;j<n;j++){
                if(M[i][j] == 0) cout << setw(12) << "-";
                else cout << setw(12) << M[i][j];
            }
            cout << "\n";
        }
    }

    // --------------------------
    // MATRIZ DE TEMPOS
    // --------------------------
    void printMatrixTime() {
        cout << "\nMATRIZ DE TEMPOS (h):\n\n";
        vector<vector<double>> M(n, vector<double>(n, 0));

        for(int u=0; u<n; u++){
            for(size_t i=0;i<adj[u].size();i++){
                int v = adj[u][i].to;
                M[u][v] = adj[u][i].time;
            }
        }

        cout << "            ";
        for(int i=0;i<n;i++) cout << setw(12) << names[i];
        cout << "\n";

        for(int i=0;i<n;i++){
            cout << setw(12) << names[i];
            for(int j=0;j<n;j++){
                if(M[i][j] == 0) cout << setw(12) << "-";
                else cout << setw(12) << M[i][j];
            }
            cout << "\n";
        }
    }

    // --------------------------
    // EXIBIR VÉRTICES
    // --------------------------
    void printVertices() {
        cout << "\nVERTICES (" << n << "):\n\n";
        for(int i=0;i<n;i++){
            cout << i << ": " << names[i] << "\n";
        }
        cout << "\n";
    }

    // helper to convert transport enum to string
    string transportName(Transport m) {
        if(m == AVIAO) return "AVIAO";
        return "TREM";
    }

    // --------------------------
    // EXIBIR ARESTAS
    // --------------------------
    void printEdges() {
        cout << "\nARESTAS (transporte | custo USD / distancia km / tempo h):\n\n";

        set<pair<int,int>> seen;

        for(int u=0; u<n; u++){
            for(size_t i=0;i<adj[u].size();i++){
                int v = adj[u][i].to;

                if(seen.count(make_pair(v,u))) continue;
                seen.insert(make_pair(u,v));

                cout << names[u] << " <-> " << names[v]
                     << " | Transporte: " << transportName(adj[u][i].mode)
                     << " | Custo: " << adj[u][i].cost
                     << " USD, Dist: " << adj[u][i].dist
                     << " km, Tempo: " << adj[u][i].time << " h\n";
            }
        }
        cout << "\n";
    }

    bool findEdge(int u, int v, Edge &out) {
        for(size_t i=0;i<adj[u].size();i++){
            if(adj[u][i].to == v) { out = adj[u][i]; return true; }
        }
        return false;
    }

    // --------------------------
    // DIJKSTRA
    // --------------------------
    void dijkstra(int s, int t, int metric) {
        vector<double> dist(n, 1e18);
        vector<int> parent(n, -1);
        dist[s] = 0;

        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
        pq.push(make_pair(0, s));

        while(!pq.empty()) {
            double d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if(d > dist[u]) continue;

            for(size_t i=0;i<adj[u].size();i++){
                Edge e = adj[u][i];
                double w = (metric==0? e.cost : metric==1? e.dist : e.time);

                if(dist[e.to] > dist[u] + w) {
                    dist[e.to] = dist[u] + w;
                    parent[e.to] = u;
                    pq.push(make_pair(dist[e.to], e.to));
                }
            }
        }

        if(dist[t] == 1e18) {
            cout << "Sem caminho!\n";
            return;
        }

        vector<int> path;
        for(int cur=t; cur!=-1; cur = parent[cur]) path.push_back(cur);
        reverse(path.begin(), path.end());

        cout << "\nMelhor caminho:\n";
        for(size_t i=0;i<path.size();i++){
            cout << names[path[i]];
            if(i+1<path.size()) cout << " -> ";
        }
        cout << "\n";

        double totalCost = 0.0, totalDist = 0.0, totalTime = 0.0;
        for(size_t i=0;i+1<path.size();i++){
            Edge e;
            if(findEdge(path[i], path[i+1], e)) {
                totalCost += e.cost;
                totalDist += e.dist;
                totalTime += e.time;
            }
        }

        cout << fixed << setprecision(2);
        cout << "Custo total: " << totalCost << " USD\n";
        cout << "Dist total: " << totalDist << " km\n";
        cout << "Tempo total: " << totalTime << " h\n";
    }

    // --------------------------
    // MST (PRIM)
    // --------------------------
    void primMST() {
        vector<double> key(n, 1e18);
        vector<int> parent(n, -1);
        vector<bool> inMST(n, false);

        key[0] = 0;

        for(int cnt=0; cnt<n; cnt++){
            int u=-1;
            for(int i=0;i<n;i++){
                if(!inMST[i] && (u==-1 || key[i]<key[u])) u=i;
            }
            if(u==-1) break;
            inMST[u] = true;

            for(size_t i=0;i<adj[u].size();i++){
                Edge e = adj[u][i];

                if(!inMST[e.to] && e.cost < key[e.to]) {
                    key[e.to] = e.cost;
                    parent[e.to] = u;
                }
            }
        }

        cout << "\nMST (Prim) - arestas escolhidas:\n";
        double totalCost = 0, totalDist = 0, totalTime = 0;

        for(int v=1; v<n; v++){
            int u = parent[v];
            if(u == -1) continue;

            Edge e;
            if(findEdge(u, v, e)) {
                totalCost += e.cost;
                totalDist += e.dist;
                totalTime += e.time;

                cout << names[u] << " - " << names[v]
                     << " | Transporte: " << transportName(e.mode)
                     << " | " << e.cost << " USD, "
                     << e.dist << " km, " << e.time << " h\n";
            }
        }

        cout << fixed << setprecision(2);
        cout << "Custo total da MST: " << totalCost << " USD\n";
        cout << "Dist total da MST: " << totalDist << " km\n";
        cout << "Tempo total da MST: " << totalTime << " h\n";
    }
};

int main() {
    Graph G;
    int opcao = -1;

    while(true) {
        cout << "\n=========================\n";
        cout << "       MENU GRAFOS       \n";
        cout << "=========================\n";
        cout << "(Obs: Brasil -> Europa = AVIAO; Europa -> Europa = TREM)\n\n";
        cout << "1 - Mostrar matriz de custos\n";
        cout << "2 - Mostrar matriz de distâncias\n";
        cout << "3 - Mostrar matriz de tempos\n";
        cout << "4 - Rodar Dijkstra\n";
        cout << "5 - Rodar MST (Prim)\n";
        cout << "6 - Mostrar lista de vértices\n";
        cout << "7 - Mostrar lista de arestas\n";
        cout << "0 - Sair\n";
        cout << "Escolha: ";

        cin >> opcao;

        if(cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nEntrada inválida!\n";
            continue;
        }

        if(opcao == 0) {
            cout << "\nSaindo...\n";
            break;
        }

        switch(opcao) {
            case 1: G.printMatrixCost(); break;
            case 2: G.printMatrixDist(); break;
            case 3: G.printMatrixTime(); break;

            case 4: {
                int origem, destino, tipo;
                cout << "Origem (0-6): ";
                cin >> origem;
                cout << "Destino (0-6): ";
                cin >> destino;
                cout << "Métrica (0=cost, 1=dist, 2=time): ";
                cin >> tipo;

                if(origem < 0 || origem >= 7 || destino < 0 || destino >= 7 || tipo < 0 || tipo > 2) {
                    cout << "Entradas inválidas para Dijkstra.\n";
                } else {
                    G.dijkstra(origem, destino, tipo);
                }
                break;
            }

            case 5: G.primMST(); break;
            case 6: G.printVertices(); break;
            case 7: G.printEdges(); break;

            default:
                cout << "\nOpção inválida!\n";
        }

        cout << "\nPressione ENTER para continuar...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();

        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    return 0;
}
