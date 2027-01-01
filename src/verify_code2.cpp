// usage: verify_code2 t b R words file
// Second checker for mixed covering codes: compares every possible word directly with every codeword.
// Words have t ternary digits followed by b binary digits. Exit status 0 means the code is valid.
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>
int main(int argc, char** argv) {
  if (argc != 6) return 2;
  int t = atoi(argv[1]), b = atoi(argv[2]), R = atoi(argv[3]), want = atoi(argv[4]), n = t + b;
  std::ifstream in(argv[5]);
  std::vector<std::string> code;
  for (std::string s; in >> s;) {
    bool ok = (int)s.size() == n;
    for (int i = 0; ok && i < n; i++) ok = s[i] >= '0' && s[i] < (i < t ? '3' : '2');
    if (!ok) { std::cout << "FAIL bad word " << s << "\n"; return 1; }
    code.push_back(s);
  }
  if ((int)code.size() != want || std::set<std::string>(code.begin(), code.end()).size() != code.size()) {
    std::cout << "FAIL wrong number of words, or a repeated word\n"; return 1;
  }
  long total = 0, missed = 0;
  std::string w(n, '0');
  for (;;) {
    total++;
    bool hit = false;
    for (const auto& c : code) {
      int d = 0;
      for (int i = 0; i < n; i++) d += c[i] != w[i];
      if (d <= R) { hit = true; break; }
    }
    missed += !hit;
    int i = 0;
    while (i < n && w[i] == (i < t ? '2' : '1')) w[i++] = '0';
    if (i == n) break;
    w[i]++;
  }
  std::cout << (missed ? "FAIL" : "OK") << " K(" << t << "," << b << "," << R << ") <= " << want << ": " << total - missed << " of " << total << " words covered\n";
  return missed != 0;
}
