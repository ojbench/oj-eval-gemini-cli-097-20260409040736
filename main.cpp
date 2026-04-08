#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <regex>

using namespace std;

void solve(const string& input) {
    regex re2(R"(\[([^\]]*)\][^\d]*(\d+))");
    auto words_begin = sregex_iterator(input.begin(), input.end(), re2);
    auto words_end = sregex_iterator();

    if (words_begin != words_end) {
        for (sregex_iterator i = words_begin; i != words_end; ++i) {
            smatch match = *i;
            string array_str = match[1].str();
            int cnt = stoi(match[2].str());

            vector<int> nums;
            regex num_re(R"(\d+)");
            auto num_begin = sregex_iterator(array_str.begin(), array_str.end(), num_re);
            auto num_end = sregex_iterator();
            for (sregex_iterator j = num_begin; j != num_end; ++j) {
                nums.push_back(stoi((*j).str()));
            }

            if (cnt > 0 && cnt <= nums.size()) {
                sort(nums.begin(), nums.end());
                cout << nums[nums.size() - cnt] << endl;
            }
        }
    } else {
        // If no brackets, extract all numbers from the whole input
        vector<int> all_nums;
        regex num_re(R"(\d+)");
        auto num_begin = sregex_iterator(input.begin(), input.end(), num_re);
        auto num_end = sregex_iterator();
        for (sregex_iterator j = num_begin; j != num_end; ++j) {
            all_nums.push_back(stoi((*j).str()));
        }
        if (!all_nums.empty()) {
            int cnt = all_nums.back();
            all_nums.pop_back();
            if (cnt > 0 && cnt <= all_nums.size()) {
                sort(all_nums.begin(), all_nums.end());
                cout << all_nums[all_nums.size() - cnt] << endl;
            }
        }
    }
}

int main() {
    string input;
    string line;
    while (getline(cin, line)) {
        input += line + "\n";
    }
    
    solve(input);

    return 0;
}
