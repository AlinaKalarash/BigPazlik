//// BigPazlik.cpp : This file contains the 'main' function. Program execution begins and ends there.
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Fragment {
  int id;
  bool used = false;
  string value;
  string prefix;
  string suffix;
  int indegree;

  vector<int> neighbours;
};


// DFS з backtracking
void dfs(
  int currentId,
  vector<Fragment>& fragments,
  vector<int>& currentPath,
  vector<int>& longestPath
)
{
  fragments[currentId].used = true;
  currentPath.push_back(currentId);


  // якщо поточний шлях довший - запам'ятовуємо
  if (currentPath.size() > longestPath.size())
  {
    longestPath = currentPath;
  }

  for (int neighbour : fragments[currentId].neighbours)
  {
    if (fragments[neighbour].used)
      continue;

    dfs(
      neighbour,
      fragments,
      currentPath,
      longestPath
    );


    currentPath.pop_back();
    fragments[currentId].used = false;
  }
}

// Повертає найдовший ланцюжок текстом
void longestChain(
  vector<Fragment>& fragments
)
{
  vector<int> bestOverall;

  for (int i = 0; i < fragments.size(); i++)
  {
    if (fragments[i].indegree != 0)
      continue;

    vector<int> currentPath;
    vector<int> longestPath;

    dfs(
      i,
      fragments,
      currentPath,
      longestPath
    );

    if (longestPath.size() > bestOverall.size())
    {
      bestOverall = longestPath;
    }
  }

  if (bestOverall.empty())
  {
    // якщо коренів немає (граф містить лише цикли)
    for (int i = 0; i < fragments.size(); i++)
    {
      vector<int> currentPath;
      vector<int> longestPath;

      dfs(
        i,
        fragments,
        currentPath,
        longestPath
      );

      if (longestPath.size() > bestOverall.size())
      {
        bestOverall = longestPath;
      }
    }
  }

  cout << "\n=====================================================\n\n";
  string first = fragments[bestOverall[0]].value;
  cout << " ";
  cout << first.substr(0, first.size() - 2);
  cout << " ";
  cout << first.substr(first.size() - 2);
  cout << " ";

  for (int i = 1; i < bestOverall.size() - 1; i++)
  {
    string value = fragments[bestOverall[i]].value;
    // середина
    cout << " ";
    cout << value.substr(2, value.size() - 4);
    // суфікс
    cout << " ";
    cout << value.substr(value.size() - 2);
  }

  if (bestOverall.size() > 1)
  {
    string last = fragments[bestOverall.back()].value;
    cout << " ";
    cout << last.substr(2);
  }
  cout << " ";

  int digits = fragments[bestOverall[0]].value.size();
  int frags = bestOverall.size();
  for (int i = 1; i < bestOverall.size(); i++) {
    digits += fragments[bestOverall[i]].value.size() - 2;
  }
  cout << "\n\nLength : " << digits << " digits\n";
  cout << "\n\Fragments : " << frags << "\n";
  cout << "\n=====================================================\n";
}


int main(int argc, char* argv[])
{
  if (argc != 2)
  {
    cout << "Usage: BigPazlik <input_file>" << endl;
    return 1;
  }

  ifstream file(argv[1]);
  if (!file.is_open())
  {
    cout << "Can't open file!" << endl;
    return 1;
  }

  vector<Fragment> fragments;

  string line;
  int id = 0;


  while (getline(file, line))
  {
    if (line.size() < 4)
    {
      continue;
    }

    Fragment fragment;

    fragment.id = id++;
    fragment.value = line;

    fragment.used = false;

    fragment.prefix = line.substr(0, 2);
    fragment.suffix = line.substr(line.size() - 2, 2);

    fragments.push_back(fragment);
  }

  for (int i = 0; i < fragments.size(); i++) {
    for (int j = 0; j < fragments.size(); j++) {
      if (i == j)
        continue;

      if (fragments[i].suffix == fragments[j].prefix) {
        fragments[i].neighbours.push_back(j);
        fragments[j].indegree++;
      }
    }
  }

  // Вивід
  longestChain(fragments);
}