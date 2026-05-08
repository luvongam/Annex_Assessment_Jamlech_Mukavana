#include <bits/stdc++.h>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

// CURL write callback
size_t cb(void* data, size_t size, size_t nmemb, string* out) {
    size_t totalSize = size * nmemb;
    out->append((char*)data, totalSize);
    return totalSize;
}

// HTTP GET request
string request(string url) {
    CURL* curl = curl_easy_init();
    string res;

    if (!curl) return "";

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &res);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode code = curl_easy_perform(curl);

    curl_easy_cleanup(curl);

    if (code != CURLE_OK) {
        return "";
    }

    return res;
}

// Core logic
vector<string> topArticles(int limit) {

    vector<pair<int, string>> articles;

    int totalPages = 1;

    for (int page = 1; page <= totalPages; page++) {

        string url =
            "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);

        string response = request(url);

        if (response.empty()) continue;

        json obj = json::parse(response, nullptr, false);
        if (obj.is_discarded()) continue;

        totalPages = obj.value("total_pages", 1);

        for (auto &item : obj["data"]) {

            string name = "";

            if (!item["title"].is_null())
                name = item["title"];
            else if (!item["story_title"].is_null())
                name = item["story_title"];

            if (name.empty())
                continue;

            int comments = 0;

            if (!item["num_comments"].is_null())
                comments = item["num_comments"];

            articles.push_back({comments, name});
        }
    }

    sort(articles.begin(), articles.end(),
        [](const auto &a, const auto &b) {

            if (a.first != b.first)
                return a.first > b.first; // more comments first

            return a.second < b.second; // lexicographically smaller first
        });

    vector<string> ans;

    for (int i = 0; i < limit && i < (int)articles.size(); i++)
        ans.push_back(articles[i].second);

    return ans;
}

// Entry point
int main() {

    int limit;
    cin >> limit;

    vector<string> result = topArticles(limit);

    for (auto &s : result) {
        cout << s << endl;
    }

    return 0;
}