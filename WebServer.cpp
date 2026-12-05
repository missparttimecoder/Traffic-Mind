// WebServer.cpp - tiny HTTP server that connects the TrafficMind web interface
// (web/index.html) to the real Graph, CircularQueue and MaxHeap classes.
// No external libraries: plain sockets (Winsock on Windows, POSIX elsewhere).

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
typedef SOCKET sock_t;
#define CLOSESOCK closesocket
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
typedef int sock_t;
#define CLOSESOCK close
#define INVALID_SOCKET (-1)
#endif

#include <climits>
#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>
#include <vector>
#include "WebServer.h"
#include "Graph.h"
#include "CircularQueue.h"
#include "MaxHeap.h"

// Friend of Graph, CircularQueue and MaxHeap: lets the server read their data
// so the browser can draw it. All changes still go through the original methods.
struct WebBridge
{
    struct App { Graph city; CircularQueue queue; MaxHeap heap; };
    static App* app;

    // ---------- JSON helpers ----------
    static string esc(const string& s)
    {
        string r;
        for (char c : s)
        {
            if (c == '"' || c == '\\') { r += '\\'; r += c; }
            else if (c == '\n' || c == '\r') r += ' ';
            else r += c;
        }
        return r;
    }

    static string matrixJSON(const int m[6][6])
    {
        ostringstream o;
        o << "[";
        for (int i = 0; i < 6; i++)
        {
            o << (i ? "," : "") << "[";
            for (int j = 0; j < 6; j++) o << (j ? "," : "") << m[i][j];
            o << "]";
        }
        o << "]";
        return o.str();
    }

    static string stateJSON()
    {
        Graph& g = app->city;
        CircularQueue& q = app->queue;
        MaxHeap& h = app->heap;
        ostringstream o;

        o << "{\"mat\":" << matrixJSON(g.matrix)
            << ",\"base\":" << matrixJSON(g.baseMatrix)
            << ",\"cnt\":" << matrixJSON(g.trafficCount)
            << ",\"Q\":{\"a\":[";
        for (int i = 0; i < CircularQueue::SIZE; i++)
        {
            bool used = ((i - q.front + CircularQueue::SIZE) % CircularQueue::SIZE) < q.count;
            o << (i ? "," : "");
            if (used)
                o << "{\"n\":\"" << esc(q.queue[i].name) << "\",\"f\":" << q.queue[i].from
                << ",\"t\":" << q.queue[i].to << "}";
            else
                o << "null";
        }
        o << "],\"front\":" << q.front << ",\"rear\":" << q.rear
            << ",\"count\":" << q.count << "},\"H\":[";
        for (int i = 0; i < h.heapSize; i++)
        {
            o << (i ? "," : "") << "{\"n\":\"" << esc(h.heap[i].name) << "\",\"p\":" << h.heap[i].priority
                << ",\"f\":" << h.heap[i].from << ",\"t\":" << h.heap[i].to << "}";
        }
        o << "]}";
        return o.str();
    }

    static string listJSON(const vector<int>& v)
    {
        ostringstream o;
        o << "[";
        for (size_t i = 0; i < v.size(); i++) o << (i ? "," : "") << v[i];
        o << "]";
        return o.str();
    }

    // ---------- visit order for the map animation (same logic as Graph.cpp) ----------
    static vector<int> tracePath(const int parent[], int d)
    {
        vector<int> p;
        for (int c = d; c != -1; c = parent[c]) p.insert(p.begin(), c);
        return p;
    }

    static void bfsData(int s, int d, vector<int>& order, vector<int>& path)
    {
        Graph& g = app->city;
        int parent[6], q[6], front = 0, rear = 0;
        bool vis[6] = {};
        for (int i = 0; i < 6; i++) parent[i] = -1;
        q[rear++] = s; vis[s] = true;
        while (front < rear)
        {
            int u = q[front++];
            order.push_back(u);
            if (u == d) break;
            for (int i = 0; i < 6; i++)
                if (g.matrix[u][i] != -1 && i != u && !vis[i]) { vis[i] = true; parent[i] = u; q[rear++] = i; }
        }
        if (vis[d]) path = tracePath(parent, d);
    }

    static void dfsData(int u, bool vis[], vector<int>& order)
    {
        vis[u] = true;
        order.push_back(u);
        for (int i = 0; i < 6; i++)
            if (app->city.matrix[u][i] != -1 && i != u && !vis[i]) dfsData(i, vis, order);
    }

    static int dijkstraData(int s, int d, vector<int>& order, vector<int>& path)
    {
        Graph& g = app->city;
        int dist[6], parent[6];
        bool vis[6] = {};
        for (int i = 0; i < 6; i++) { dist[i] = INT_MAX; parent[i] = -1; }
        dist[s] = 0;
        for (int k = 0; k < 6; k++)
        {
            int u = -1, best = INT_MAX;
            for (int i = 0; i < 6; i++) if (!vis[i] && dist[i] < best) { best = dist[i]; u = i; }
            if (u == -1) break;
            vis[u] = true;
            order.push_back(u);
            for (int v = 0; v < 6; v++)
                if (g.matrix[u][v] > 0 && !vis[v] && dist[u] + g.matrix[u][v] < dist[v])
                {
                    dist[v] = dist[u] + g.matrix[u][v]; parent[v] = u;
                }
        }
        if (dist[d] == INT_MAX) return -1;
        path = tracePath(parent, d);
        return dist[d];
    }

    // ---------- request handling ----------
    static int num(map<string, string>& P, const string& k, int lo, int hi)
    {
        int v = P.count(k) ? atoi(P[k].c_str()) : 0;
        return v < lo ? lo : (v > hi ? hi : v);
    }

    // Runs one command with the real classes and returns a JSON reply.
    // Everything the classes print with cout is captured and sent to the page's log.
    static string handle(const string& cmd, map<string, string>& P)
    {
        if (!app) app = new App();
        if (cmd == "reset") { delete app; app = new App(); }

        ostringstream captured;
        streambuf* old = cout.rdbuf(captured.rdbuf());

        vector<int> order, path;
        int time = -1;
        bool hasRoute = false;
        int f = num(P, "f", 0, 5), t = num(P, "t", 0, 5);
        int s = num(P, "s", 0, 5), d = num(P, "d", 0, 5);

        if (cmd == "add")
        {
            string name = P["name"];
            if (name.empty()) cout << "Enter a vehicle name.\n";
            else if (f == t) cout << "Starting location and destination cannot be the same!\n";
            else if (P["type"] == "e")
            {
                int pr = num(P, "p", 0, 99);
                if (pr < 1 || pr > 10) cout << "Invalid priority! Choose 1-10.\n";
                else if (app->heap.insert(name, pr, f, t)) app->city.addVehiclesToRoad(f, t, 1);
            }
            else if (app->queue.enqueue(name, f, t)) app->city.addVehiclesToRoad(f, t, 1);
        }
        else if (cmd == "procn")
        {
            int a, b;
            if (app->queue.dequeue(a, b)) app->city.removeVehicleFromRoad(a, b);
        }
        else if (cmd == "proce")
        {
            int a, b;
            if (app->heap.removeMax(a, b)) app->city.removeVehicleFromRoad(a, b);
        }
        else if (cmd == "cong")
        {
            if (f == t) cout << "Choose two different locations!\n";
            else app->city.updateCongestion(f, t, num(P, "l", 0, 9));
        }
        else if (cmd == "bfs")
        {
            hasRoute = true;
            app->city.findRouteBFS(s, d);
            bfsData(s, d, order, path);
        }
        else if (cmd == "dfs")
        {
            hasRoute = true;
            app->city.exploreDFS(s);
            bool vis[6] = {};
            dfsData(s, vis, order);
        }
        else if (cmd == "dijkstra")
        {
            hasRoute = true;
            app->city.shortestRoute(s, d);
            time = dijkstraData(s, d, order, path);
        }

        cout.rdbuf(old);

        // Keep the short messages, drop the big congestion table the classes print.
        ostringstream log;
        string line;
        istringstream in(captured.str());
        bool first = true;
        while (getline(in, line))
        {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.empty() || line.find(" | ") != string::npos || line == "ROAD CONGESTION STATUS") continue;
            log << (first ? "" : ",") << "\"" << esc(line) << "\"";
            first = false;
        }

        ostringstream out;
        out << "{\"state\":" << stateJSON() << ",\"log\":[" << log.str() << "]";
        if (hasRoute)
        {
            out << ",\"order\":" << listJSON(order) << ",\"path\":";
            if (path.empty()) out << "null"; else out << listJSON(path);
            out << ",\"time\":" << time;
        }
        out << "}";
        return out.str();
    }
};
WebBridge::App* WebBridge::app = nullptr;

// ---------- minimal HTTP ----------
static string urlDecode(const string& s)
{
    string r;
    for (size_t i = 0; i < s.size(); i++)
    {
        if (s[i] == '+') r += ' ';
        else if (s[i] == '%' && i + 2 < s.size()) { r += (char)strtol(s.substr(i + 1, 2).c_str(), nullptr, 16); i += 2; }
        else r += s[i];
    }
    return r;
}

static void sendReply(sock_t c, const string& status, const string& type, const string& body)
{
    string head = "HTTP/1.1 " + status + "\r\nContent-Type: " + type +
        "\r\nContent-Length: " + to_string(body.size()) +
        "\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n";
    string all = head + body;
    size_t sent = 0;
    while (sent < all.size())
    {
        int n = (int)send(c, all.c_str() + sent, (int)(all.size() - sent), 0);
        if (n <= 0) break;
        sent += n;
    }
}

static bool loadPage(string& html)
{
    const char* paths[] = { "web/index.html", "../web/index.html", "../../web/index.html",
                            "Trafic-Mind/web/index.html", "../Trafic-Mind/web/index.html" };
    for (const char* p : paths)
    {
        ifstream f(p, ios::binary);
        if (f) { stringstream b; b << f.rdbuf(); html = b.str(); return true; }
    }
    return false;
}

void runWebServer(int port)
{
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) { cout << "Could not start Winsock.\n"; return; }
#endif
    string html;
    if (!loadPage(html))
    {
        cout << "Could not find web/index.html. Keep the 'web' folder next to your source files.\n";
        return;
    }

    sock_t server = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (const char*)&yes, sizeof(yes));

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);   // this computer only
    addr.sin_port = htons((unsigned short)port);

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) != 0 || listen(server, 8) != 0)
    {
        cout << "Could not start the server on port " << port << " (is it already running?).\n";
        CLOSESOCK(server);
        return;
    }

    cout << "\nTrafficMind web interface running at http://localhost:" << port << "\n";
    cout << "Close this window or press Ctrl+C to stop.\n";
#ifdef _WIN32
    system(("start http://localhost:" + to_string(port)).c_str());
#endif

    while (true)
    {
        sock_t c = accept(server, nullptr, nullptr);
        if (c == INVALID_SOCKET) continue;

        char buf[4096];
        int n = (int)recv(c, buf, sizeof(buf) - 1, 0);
        if (n <= 0) { CLOSESOCK(c); continue; }
        buf[n] = 0;

        string req(buf), method, target;
        istringstream rl(req.substr(0, req.find("\r\n")));
        rl >> method >> target;

        string path = target, query;
        size_t q = target.find('?');
        if (q != string::npos) { path = target.substr(0, q); query = target.substr(q + 1); }

        if (path == "/" || path == "/index.html")
        {
            loadPage(html);   // re-read so edits to the page show on refresh
            sendReply(c, "200 OK", "text/html; charset=utf-8", html);
        }
        else if (path.rfind("/api/", 0) == 0)
        {
            map<string, string> P;
            istringstream qs(query);
            string kv;
            while (getline(qs, kv, '&'))
            {
                size_t e = kv.find('=');
                if (e != string::npos) P[urlDecode(kv.substr(0, e))] = urlDecode(kv.substr(e + 1));
            }
            sendReply(c, "200 OK", "application/json", WebBridge::handle(path.substr(5), P));
        }
        else sendReply(c, "404 Not Found", "text/plain", "Not found");

        CLOSESOCK(c);
    }
}