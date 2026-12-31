// Second checker, written to work the opposite way round from verify.py.
// verify.py walks the blocks and collects the t-subsets they contain.
// This walks every t-subset of the points and looks for a block that contains it.
// usage: verify2 v k t expected_blocks file      (one block per line, points 1..v, v <= 64)
#include <bitset>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>
int main(int argc, char** argv) {
  if (argc != 6) { std::fprintf(stderr, "usage: verify2 v k t expected_blocks file\n"); return 2; }
  int v = std::atoi(argv[1]), k = std::atoi(argv[2]), t = std::atoi(argv[3]);
  size_t want = std::strtoull(argv[4], nullptr, 10);
  if (v < 1 || v > 64 || k < t || k > v || t < 1) { std::fprintf(stderr, "bad parameters\n"); return 2; }
  std::ifstream in(argv[5]);
  if (!in) { std::fprintf(stderr, "cannot open %s\n", argv[5]); return 2; }
  std::vector<uint64_t> blocks;
  std::string line;
  while (std::getline(in, line)) {
    std::istringstream s(line);
    uint64_t m = 0; int n = 0; std::string w;
    while (s >> w) {
      char* end; long p = std::strtol(w.c_str(), &end, 10);
      if (*end || p < 1 || p > v || (m >> (p - 1) & 1)) { std::printf("FAIL bad point '%s'\n", w.c_str()); return 1; }
      m |= uint64_t(1) << (p - 1); n++;
    }
    if (n == 0) continue;
    if (n != k) { std::printf("FAIL block of size %d\n", n); return 1; }
    blocks.push_back(m);
  }
  if (blocks.size() != want || std::set<uint64_t>(blocks.begin(), blocks.end()).size() != want) {
    std::printf("FAIL %zu blocks, expected %zu distinct\n", blocks.size(), want); return 1; }
  std::vector<int> c(t);
  for (int i = 0; i < t; i++) c[i] = i;
  unsigned long long total = 0, missing = 0;
  while (true) {
    uint64_t m = 0;
    for (int x : c) m |= uint64_t(1) << x;
    bool hit = false;
    for (uint64_t b : blocks) if ((b & m) == m) { hit = true; break; }
    total++; missing += !hit;
    int i = t - 1;
    while (i >= 0 && c[i] == v - t + i) i--;
    if (i < 0) break;
    c[i]++;
    for (int j = i + 1; j < t; j++) c[j] = c[j - 1] + 1;
  }
  std::printf("%s (%d, %d, %d) blocks %zu t-subsets %llu uncovered %llu\n", missing ? "FAIL" : "OK", v, k, t, blocks.size(), total, missing);
  return missing != 0;
}
