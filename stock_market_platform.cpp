#include <fstream>
#include <iostream>
#include <list>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// ---------------- COLOR CODES (ANSI) ----------------

const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[33m";
const string GREEN = "\033[32m";
const string MAGENTA = "\033[35m";
const string BLUE = "\033[34m";
const string RED = "\033[31m";

void printBoxTop(const string &color, const string &title) {
  cout << "\n"
       << color << BOLD
       << "+-------------------------------------------------------------------"
          "--+\n"
       << "  " << title << "\n"
       << "+-------------------------------------------------------------------"
          "--+"
       << RESET << "\n";
}

void printBoxBottom(const string &color) {
  cout << color << BOLD
       << "+-------------------------------------------------------------------"
          "--+"
       << RESET << "\n";
}

// ---------------- MODULE 1: Queue (News Processing) ----------------

struct NewsArticle {
  int id;
  string source;
  string headline;
};

vector<NewsArticle> loadNews(const string &filename) {
  vector<NewsArticle> articles;
  ifstream file(filename);
  if (!file) {
    cout << "Error: could not open " << filename << "\n";
    return articles;
  }

  string line;
  while (getline(file, line)) {
    if (line.empty())
      continue;
    stringstream ss(line);
    string idStr, source, headline;
    getline(ss, idStr, '|');
    getline(ss, source, '|');
    getline(ss, headline, '|');
    articles.push_back({stoi(idStr), source, headline});
  }
  return articles;
}

void newsProcessingQueueDemo() {
  printBoxTop(CYAN, "MODULE 1: News Processing Using Queue (FIFO)");

  vector<NewsArticle> articles = loadNews("news.txt");
  if (articles.empty()) {
    cout << RED << "No news data loaded.\n" << RESET;
    printBoxBottom(CYAN);
    return;
  }

  queue<NewsArticle> newsQueue;
  cout << "\nLoaded from news.txt:\n";
  for (auto &a : articles) {
    cout << "  [" << a.id << "] " << a.headline << "\n";
    newsQueue.push(a);
  }

  cout << "\nProcessing order (FIFO):\n";
  int step = 1;
  while (!newsQueue.empty()) {
    NewsArticle current = newsQueue.front();
    newsQueue.pop();
    cout << "  Step " << step++ << ": Article #" << current.id << " from "
         << current.source << " -> \"" << current.headline << "\"\n";
  }
  printBoxBottom(CYAN);
}

// ---------------- MODULE 2: Quick Sort (Event Ranking) ----------------

struct MarketEvent {
  string eventName;
  int influenceScore;
};

vector<MarketEvent> loadEvents(const string &filename) {
  vector<MarketEvent> events;
  ifstream file(filename);
  if (!file) {
    cout << "Error: could not open " << filename << "\n";
    return events;
  }

  string line;
  while (getline(file, line)) {
    if (line.empty())
      continue;
    stringstream ss(line);
    string name, scoreStr;
    getline(ss, name, '|');
    getline(ss, scoreStr, '|');
    events.push_back({name, stoi(scoreStr)});
  }
  return events;
}

int partition(vector<MarketEvent> &events, int low, int high) {
  int pivot = events[high].influenceScore;
  int i = low - 1;
  for (int j = low; j < high; j++) {
    if (events[j].influenceScore > pivot) {
      i++;
      swap(events[i], events[j]);
    }
  }
  swap(events[i + 1], events[high]);
  return i + 1;
}

void quickSort(vector<MarketEvent> &events, int low, int high) {
  if (low < high) {
    int pivotIndex = partition(events, low, high);
    quickSort(events, low, pivotIndex - 1);
    quickSort(events, pivotIndex + 1, high);
  }
}

void printEvents(const vector<MarketEvent> &events, const string &label) {
  cout << "\n" << BOLD << label << RESET << ":\n";
  for (size_t i = 0; i < events.size(); i++) {
    int score = events[i].influenceScore;
    string barColor = (score >= 80) ? RED : (score >= 50) ? YELLOW : GREEN;
    string bar(score / 5, '#'); // simple bar, 1 char per 5 points
    cout << "  " << (i + 1) << ". " << events[i].eventName << " " << barColor
         << "[" << bar << "] " << score << RESET << "\n";
  }
}

void eventImpactRankingDemo() {
  printBoxTop(YELLOW, "MODULE 2: Event Impact Ranking Using Quick Sort");

  vector<MarketEvent> events = loadEvents("events.txt");
  if (events.empty()) {
    cout << RED << "No event data loaded.\n" << RESET;
    printBoxBottom(YELLOW);
    return;
  }

  printEvents(events, "Loaded from events.txt (raw order)");
  quickSort(events, 0, events.size() - 1);
  printEvents(events, "After Quick Sort (ranked by influence, highest first)");
  printBoxBottom(YELLOW);
}

// ---------------- MODULE 3: Binary Search (Historical Lookup) ----------------

struct StockRecord {
  int dateKey;
  double closePrice;
};

vector<StockRecord> loadStockRecords(const string &filename) {
  vector<StockRecord> records;
  ifstream file(filename);
  if (!file) {
    cout << "Error: could not open " << filename << "\n";
    return records;
  }

  string line;
  while (getline(file, line)) {
    if (line.empty())
      continue;
    stringstream ss(line);
    string dateStr, priceStr;
    getline(ss, dateStr, '|');
    getline(ss, priceStr, '|');
    records.push_back({stoi(dateStr), stod(priceStr)});
  }
  return records;
}

int binarySearchRecord(const vector<StockRecord> &records, int targetDate) {
  int low = 0, high = records.size() - 1;
  while (low <= high) {
    int mid = low + (high - low) / 2;
    if (records[mid].dateKey == targetDate)
      return mid;
    else if (records[mid].dateKey < targetDate)
      low = mid + 1;
    else
      high = mid - 1;
  }
  return -1;
}

void historicalMarketSearchDemo() {
  printBoxTop(GREEN, "MODULE 3: Historical Market Search Using Binary Search");

  vector<StockRecord> records = loadStockRecords("stock_records.txt");
  if (records.empty()) {
    cout << RED << "No stock record data loaded.\n" << RESET;
    printBoxBottom(GREEN);
    return;
  }

  cout << "\nLoaded from stock_records.txt (date : close price):\n";
  for (auto &r : records)
    cout << "  " << r.dateKey << " : $" << r.closePrice << "\n";

  int targetDate;
  cout << "\nEnter a date to search (YYYYMMDD): ";
  cin >> targetDate;

  int index = binarySearchRecord(records, targetDate);
  if (index != -1)
    cout << GREEN << "Found! " << RESET << "Closing price on " << targetDate
         << " was $" << records[index].closePrice << " (index " << index
         << ")\n";
  else
    cout << RED << "No record found for date " << targetDate << RESET << "\n";
  printBoxBottom(GREEN);
}

// ---------------- MODULE 4: Graph (Sector Relationships) ----------------

class SectorGraph {
private:
  unordered_map<string, list<string>> adjList;

public:
  void addSector(const string &sector) {
    if (adjList.find(sector) == adjList.end())
      adjList[sector] = list<string>();
  }

  void addRelationship(const string &a, const string &b) {
    addSector(a);
    addSector(b);
    adjList[a].push_back(b);
    adjList[b].push_back(a);
  }

  void printGraph() {
    cout << "\nSector Relationship Graph (adjacency list):\n";
    for (auto &pair : adjList) {
      cout << "  " << pair.first << " -> ";
      bool first = true;
      for (auto &neighbor : pair.second) {
        if (!first)
          cout << ", ";
        cout << neighbor;
        first = false;
      }
      cout << "\n";
    }
  }

  bool hasSector(const string &sector) {
    return adjList.find(sector) != adjList.end();
  }

  unordered_map<string, list<string>> &getAdjList() { return adjList; }
};

bool loadSectorGraph(const string &filename, SectorGraph &graph) {
  ifstream file(filename);
  if (!file) {
    cout << "Error: could not open " << filename << "\n";
    return false;
  }

  string line;
  while (getline(file, line)) {
    if (line.empty())
      continue;
    stringstream ss(line);
    string a, b;
    getline(ss, a, '|');
    getline(ss, b, '|');
    graph.addRelationship(a, b);
  }
  return true;
}

void sectorRelationshipDemo(SectorGraph &graph) {
  printBoxTop(MAGENTA, "MODULE 4: Sector Relationship Modeling Using Graphs");

  if (!loadSectorGraph("sectors.txt", graph)) {
    printBoxBottom(MAGENTA);
    return;
  }
  cout << "\nLoaded relationships from sectors.txt\n";
  graph.printGraph();
  printBoxBottom(MAGENTA);
}

// ---------------- MODULE 5: BFS (Influence Propagation) ----------------

void bfsTraversal(SectorGraph &graph, const string &startSector) {
  printBoxTop(BLUE, "MODULE 5: Influence Network Discovery Using BFS");

  if (!graph.hasSector(startSector)) {
    cout << RED << "\nSector \"" << startSector
         << "\" not found in the graph.\n"
         << RESET;
    printBoxBottom(BLUE);
    return;
  }

  auto &adjList = graph.getAdjList();
  unordered_map<string, bool> visited;
  queue<pair<string, int>> bfsQueue;

  bfsQueue.push({startSector, 0});
  visited[startSector] = true;

  string levelColors[] = {RED, YELLOW, GREEN, CYAN, MAGENTA, BLUE};

  cout << "\nTracing propagation from \"" << startSector << "\":\n";
  while (!bfsQueue.empty()) {
    string currentSector = bfsQueue.front().first;
    int level = bfsQueue.front().second;
    bfsQueue.pop();

    string lvlColor = levelColors[level % 6];
    cout << "  " << lvlColor << "Level " << level << ": " << currentSector
         << RESET;
    if (level == 0)
      cout << " (originating event)";
    cout << "\n";

    for (auto &neighbor : adjList[currentSector]) {
      if (!visited[neighbor]) {
        visited[neighbor] = true;
        bfsQueue.push({neighbor, level + 1});
      }
    }
  }
  printBoxBottom(BLUE);
}

// ---------------- MENU ----------------

void printMenu() {
  cout << "\n"
       << BOLD
       << "===================================================================="
          "=\n";
  cout << "   AI-BASED STOCK MARKET EVENT CORRELATION PLATFORM - DEMO MENU\n";
  cout
      << "====================================================================="
      << RESET << "\n";
  cout << " " << CYAN << "1. News Processing                 (Queue)" << RESET
       << "\n";
  cout << " " << YELLOW << "2. Event Impact Ranking             (Quick Sort)"
       << RESET << "\n";
  cout << " " << GREEN << "3. Historical Market Search         (Binary Search)"
       << RESET << "\n";
  cout << " " << MAGENTA << "4. Sector Relationship Modeling     (Graph)"
       << RESET << "\n";
  cout << " " << BLUE << "5. Influence Network Discovery      (BFS)" << RESET
       << "\n";
  cout << " 6. Run ALL modules in sequence\n";
  cout << " 0. Exit\n";
  cout
      << BOLD
      << "====================================================================="
      << RESET << "\n";
  cout << "Enter your choice: ";
}

int main() {
  SectorGraph graph;
  bool graphBuilt = false;
  int choice;

  do {
    printMenu();
    cin >> choice;

    switch (choice) {
    case 1:
      newsProcessingQueueDemo();
      break;
    case 2:
      eventImpactRankingDemo();
      break;
    case 3:
      historicalMarketSearchDemo();
      break;
    case 4:
      graph = SectorGraph();
      sectorRelationshipDemo(graph);
      graphBuilt = true;
      break;
    case 5:
      if (!graphBuilt) {
        cout << "\nGraph not built yet. Building from sectors.txt first...\n";
        sectorRelationshipDemo(graph);
        graphBuilt = true;
      }
      bfsTraversal(graph, "Semiconductors");
      break;
    case 6:
      newsProcessingQueueDemo();
      eventImpactRankingDemo();
      graph = SectorGraph();
      sectorRelationshipDemo(graph);
      graphBuilt = true;
      bfsTraversal(graph, "Semiconductors");
      break;
    case 0:
      cout << "\nExiting program. Goodbye !\n";
      break;
    default:
      cout << "\nInvalid choice. Please enter a number between 0 and 6.\n";
    }

  } while (choice != 0);

  return 0;
}