/*
    Root Finder
    Copyright (C) 2025 Antoni Sołtys

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <map>
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

// well-formed root should look like: xx-xx, and contain no "[]"
string checkRootConsistence(string root)
{
  if (root[2] != '-') return "";
  for (short i = 0; i < 5; i++) {
    if (root[i] == '[' || root[i] == ']') {
      return "";
    }
  }
  if (root[0] == '0' && root[1] == '0') {
    return "";
  }
  if (root[3] == '0' && root[4] == '0') {
    return "";
  }
  return root;
}

string extractRoot(string str, int position)
{
  // reconstructions are uncertain and their roots to
  if (str[0] == '*') return "";
  else if (position == 0 && str.length()<5) return "";
  else if (position+3 > str.length()) return "";
  else {
    return checkRootConsistence(str.substr(position, 5));
  }
}

vector<int> generateShiftTable(string str)
{
  vector<int> shifts;
  for (size_t i = 0, j=1; i < str.length() && j < str.length(); i++) {
    if (str[i] == str[j]) j++;
    else j = 0;
    shifts.push_back(j);
  }
  return shifts;
}

bool rootLookupKMP(string text, string root)
{
  vector<int> shifts = generateShiftTable(root);
  int j = 0;
  for (size_t i = 0; i < text.length() && j < root.length(); i++) {
    if (text[i] == root[j]) {
      j++;
    }
    else {
      if (j) j = shifts[j-1];
    }
  }
  if (j == root.length()) return true;
  else return false;
}

int main(int argc, char const *argv[]) {
  map<string,short> words, roots, tmps;
  string word, root;
  int pos = 0, occurences = 0, checked = 0;
  while (!cin.eof()) {
    cerr << "Loading word list. " << occurences << " loaded.\r";
    cin >> word;
    words[word]++;
    occurences++;
  }
  cerr << endl;
  //last word is read twice, mitigate result of that
  words[word]--;
  //for every entry we have
  for (pair<string, short> entry : words) {
    pos = 0;
    // for every root of the entry
    if (entry.first.length() < 5) {
      continue;
    }
    while (pos < entry.first.length()-4) {
      root = extractRoot(entry.first, pos);
      pos += 3;
      if (root == "" || roots.count(root)) {
        continue;
      }
      occurences = entry.second;
      checked = 1;
      tmps.clear();
      tmps[entry.first] = entry.second;
      //for every compared entry
      for (pair<string,short> compared : words) {
        //show silly progress
        cerr << "Lookup of root \"" << root << "\". Progress: " << (int)(100.0*checked/(words.size())) << "%\r";
        //don't check root source twice
        if (entry.first != compared.first) {
          if (rootLookupKMP(compared.first, root)) {
            occurences += compared.second;
            tmps[compared.first] = compared.second;
          }
        }
        checked++;
      }
      roots[root] = occurences;
      if (tmps.size() == 2 && tmps.count("*"s+entry.first)) {
        continue; // useless root (only in 1 word)
      }
      if (tmps.size() > 1) {
        cerr << endl;
        cout << "ROOT: " << root << endl;
        cout << "Occurences: " << occurences << endl;
        cout << "Words: " << endl;
        //reuse 'checked' for width manipulation
        checked = to_string(occurences).length();
        //check if it is possible that any entry.second's width may be as wide as occurences'
        checked--;
        for (pair<string,short> ocr : tmps) {
          if (to_string(ocr.second).length() > checked) {
            checked++;
            break;
          }
        }
        for (pair<string,short> ocr : tmps) {
          cout << setw(checked) << ocr.second;
          cout << setw(0) << "x ";
          if (ocr.first[0] != '*') {
            cout << ' ';
          }
          cout << ocr.first << endl;
        }
        cout << endl;
      }

    }
  }
  return 0;
}
