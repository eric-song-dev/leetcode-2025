/*
Largest Files and Subdirectories Under a Directory
medium
Google
Software Engineer
Quick Overview
Given a file system exposed through a size lookup that fails on folders and a directory listing, return the k largest files beneath a starting path and the k largest first-level subfolders by total size. It tests tree traversal, size aggregation and top-k selection with deterministic tie-breaking.

A file system exposes two operations: one returns the size of a file and fails when given a directory, and the other lists the entries directly inside a directory. In this problem both operations are replaced by input data. Starting from the directory start (a URL-style path such as /home/docs), report the largest files beneath it and, in the same call, the largest first-level subdirectories.

sizes maps every file path to its size in bytes. A directory path is never a key of sizes, just as the size operation fails for a directory.
listing maps every directory path to the full paths of its immediate entries, both files and directories. A directory may have an empty entry list.
Implement largest_under(start, listing, sizes, k). It returns an object with exactly two fields:

top_files: the k largest files at any depth beneath start, as [path, size] pairs.
top_dirs: the k largest immediate subdirectories of start, as [path, total] pairs, where total is the sum of the sizes of all files at any depth beneath that subdirectory. An empty subdirectory has total 0.
Both lists are sorted by size descending, with ties broken by path ascending in code-point order over the whole path string. If fewer than k candidates exist, return all of them. "Beneath start" means reachable from start through listing; entries in listing or sizes outside that subtree are ignored. A file directly inside start can appear in top_files and never in top_dirs; a directory below the first level never appears in top_dirs, and its files count toward the total of the first-level subdirectory that contains it.

Return value by language
Python: a dict {"top_files": [...], "top_dirs": [...]} whose pairs are two-element lists [path, size].
JavaScript: an object { top_files: [...], top_dirs: [...] } whose pairs are two-element arrays.
Java: a java.util.Map<String, java.util.List<java.util.List<Object>>> with entries "top_files" and "top_dirs"; each pair holds a String path and a Long size.
C++: a std::map<std::string, std::vector<std::pair<std::string, long long>>> with entries "top_files" and "top_dirs".
A subdirectory total can reach 10^14, which exceeds 2^31-1, so sizes and totals are 64-bit integers (long in Java, long long in C++). Every value stays below 2^53.

Example 1
Input:
start = "/home"
listing = {
  "/home": ["/home/a.txt", "/home/pics", "/home/docs"],
  "/home/pics": ["/home/pics/p1.jpg", "/home/pics/p2.jpg"],
  "/home/docs": ["/home/docs/r.pdf", "/home/docs/old"],
  "/home/docs/old": ["/home/docs/old/x.log"]
}
sizes = {
  "/home/a.txt": 300,
  "/home/pics/p1.jpg": 500,
  "/home/pics/p2.jpg": 200,
  "/home/docs/r.pdf": 450,
  "/home/docs/old/x.log": 500
}
k = 2
Output: {
  "top_files": [["/home/docs/old/x.log", 500], ["/home/pics/p1.jpg", 500]],
  "top_dirs": [["/home/docs", 950], ["/home/pics", 700]]
}
Two files tie at 500 bytes, so the smaller path comes first. /home/docs totals 450 plus the 500 inside its nested old directory.

Example 2
Input: start = "/home/pics", listing and sizes as in Example 1, k = 3
Output: {
  "top_files": [["/home/pics/p1.jpg", 500], ["/home/pics/p2.jpg", 200]],
  "top_dirs": []
}
Only two files lie beneath /home/pics, so both are returned, and it has no subdirectories. The other entries in the input are outside its subtree and are ignored.

Constraints
1 <= len(listing) + len(sizes) <= 100000 and 1 <= k <= 100000.
start is a key of listing.
Every path begins with /, has no trailing /, and is at most 300 characters long. Each listed entry is its directory's path followed by / and one name made of letters, digits, . and _.
Every entry listed under a directory is a key of exactly one of sizes and listing, and appears in exactly one directory's list. There are no links or cycles.
0 <= size <= 10^9. A subdirectory total can reach 10^14, beyond a signed 32-bit integer, so use 64-bit arithmetic. All values stay below 2^53.
Directories can be nested as deeply as the number of directories allows.
Examples
Example 1
Input
('/home', {'/home': ['/home/a.txt', '/home/pics', '/home/docs'], '/home/pics': ['/home/pics/p1.jpg', '/home/pics/p2.jpg'], '/home/docs': ['/home/docs/r.pdf', '/home/docs/old'], '/home/docs/old': ['/home/docs/old/x.log']}, {'/home/a.txt': 300, '/home/pics/p1.jpg': 500, '/home/pics/p2.jpg': 200, '/home/docs/r.pdf': 450, '/home/docs/old/x.log': 500}, 2)
Output
{'top_files': [['/home/docs/old/x.log', 500], ['/home/pics/p1.jpg', 500]], 'top_dirs': [['/home/docs', 950], ['/home/pics', 700]]}
Notes
Source example 1: two files tie at 500 so the smaller path comes first, and /home/docs totals 450 plus 500 from its nested old directory.
Example 2
Input
('/home/pics', {'/home': ['/home/a.txt', '/home/pics', '/home/docs'], '/home/pics': ['/home/pics/p1.jpg', '/home/pics/p2.jpg'], '/home/docs': ['/home/docs/r.pdf', '/home/docs/old'], '/home/docs/old': ['/home/docs/old/x.log']}, {'/home/a.txt': 300, '/home/pics/p1.jpg': 500, '/home/pics/p2.jpg': 200, '/home/docs/r.pdf': 450, '/home/docs/old/x.log': 500}, 3)
Output
{'top_files': [['/home/pics/p1.jpg', 500], ['/home/pics/p2.jpg', 200]], 'top_dirs': []}
Notes
Source example 2: start sits below /home, k = 3 exceeds the two files, there are no subdirectories, and ancestor and sibling entries are ignored.
Constraints
`1 <= len(listing) + len(sizes) <= 100000`
`1 <= k <= 100000`
`start` is a key of `listing`
Every path begins with `/`, has no trailing `/`, and is at most 300 characters long
Each listed entry is its directory's path followed by `/` and one name made of letters, digits, `.` and `_`
Every entry listed under a directory is a key of exactly one of `sizes` and `listing`, and appears in exactly one directory's list; there are no links or cycles
`0 <= size <= 10^9`
A subdirectory total can reach `10^14`, beyond a signed 32-bit integer, so use 64-bit arithmetic (`long` in Java, `long long` in C++); all values stay below `2^53`
Directories can be nested as deeply as the number of directories allows
Entries in `listing` or `sizes` outside the subtree of `start` may be present and are ignored
*/

#include <map>
#include <string>
#include <utility>
#include <vector>
#include <queue>
#include <algorithm>
class Solution {
private:
    using T = std::pair<std::string, long long>;
    struct Cmp {
        bool operator()(const T& a, const T& b) const {
            if (a.second != b.second) {
                return a.second > b.second;
            }
            return a.first < b.first;
        }
    };

    void dfs(
        const std::string& path,
        const std::map<std::string, std::vector<std::string>>& listing,
        const std::map<std::string, long long>& sizes,
        std::priority_queue<T, std::vector<T>, Cmp>& topFiles,
        long long& total,
        int k
    ) {
        // base case: current path is a file
        if (sizes.count(path)) {
            auto size = sizes.at(path);

            total += size;

            topFiles.push({path, size});

            if (topFiles.size() > k) {
                topFiles.pop();
            }

            return;
        }

        // recursively traverse all children
        for (const auto& child : listing.at(path)) {
            dfs(child, listing, sizes, topFiles, total, k);
        }
    }

public:
    std::map<std::string, std::vector<std::pair<std::string, long long>>> largest_under(const std::string& start, const std::map<std::string, std::vector<std::string>>& listing, const std::map<std::string, long long>& sizes, int k) {
        // edge case
        if (k <= 0) {
            return {
                {"top_files", {}},
                {"top_dirs", {}}
            };
        }

        std::priority_queue<T, std::vector<T>, Cmp> topFiles;
        std::priority_queue<T, std::vector<T>, Cmp> topDirs;

        for (const auto& child : listing.at(start)) {
            long long total = 0;

            dfs(child, listing, sizes, topFiles, total, k);

            // only immediate subdirectories qualify
            if (!sizes.count(child)) {
                topDirs.push({child, total});

                if (topDirs.size() > k) {
                    topDirs.pop();
                }
            }
        }

        // construct the result
        std::vector<T> files;
        std::vector<T> dirs;

        while (!topFiles.empty()) {
            files.push_back(topFiles.top());
            topFiles.pop();
        }

        while (!topDirs.empty()) {
            dirs.push_back(topDirs.top());
            topDirs.pop();
        }

        std::reverse(files.begin(), files.end());
        std::reverse(dirs.begin(), dirs.end());

        return {
            {"top_files", std::move(files)},
            {"top_dirs", std::move(dirs)}
        };
    }
};