#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

struct Row {
    std::unordered_map<std::string, std::string> columns;
};

class Table {
public:
    std::vector<std::string> headers;
    std::vector<Row> rows;

    bool load_csv(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) return false;
        std::string line;
        if (!std::getline(file, line)) return false;
        if (!line.empty() && line.back() == '\r') line.pop_back();

        std::stringstream ss(line);
        std::string col;
        while (std::getline(ss, col, ',')) {
            headers.push_back(col);
        }

        while (std::getline(file, line)) {
            if (line.empty()) continue;
            if (line.back() == '\r') line.pop_back();
            std::stringstream row_ss(line);
            std::string val;
            Row row;
            size_t idx = 0;
            while (std::getline(row_ss, val, ',')) {
                if (idx < headers.size()) {
                    row.columns[headers[idx]] = val;
                }
                idx++;
            }
    void execute_query(const std::string& query_str) {
        std::vector<std::string> select_cols;
        std::string filter_col = "";
        std::string filter_op = "";
        std::string filter_val = "";
        std::string order_col = "";

        size_t select_pos = query_str.find("SELECT");
        size_t where_pos = query_str.find("WHERE");
        size_t order_pos = query_str.find("ORDER BY");

        if (select_pos == std::string::npos) return;

        size_t select_end = (where_pos != std::string::npos) ? where_pos : (order_pos != std::string::npos ? order_pos : query_str.length());
        std::string cols_str = query_str.substr(select_pos + 6, select_end - (select_pos + 6));
        
        std::stringstream css(cols_str);
        std::string c;
        while (std::getline(css, c, ',')) {
            c.erase(0, c.find_first_not_of(" \t"));
            c.erase(c.find_last_not_of(" \t") + 1);
            if (!c.empty()) select_cols.push_back(c);
        }

        if (where_pos != std::string::npos) {
            size_t where_end = (order_pos != std::string::npos) ? order_pos : query_str.length();
            std::string where_str = query_str.substr(where_pos + 5, where_end - (where_pos + 5));
            std::stringstream wss(where_str);
            wss >> filter_col >> filter_op >> filter_val;
            filter_col.erase(0, filter_col.find_first_not_of(" \t"));
            filter_col.erase(filter_col.find_last_not_of(" \t") + 1);
        }

        if (order_pos != std::string::npos) {
            std::string order_str = query_str.substr(order_pos + 8);
            order_str.erase(0, order_str.find_first_not_of(" \t"));
            order_str.erase(order_str.find_last_not_of(" \t") + 1);
            order_col = order_str;
        }

        std::vector<Row> filtered_rows;
        for (const auto& row : rows) {
            if (filter_col.empty()) {
                filtered_rows.push_back(row);
            } else {
                auto it = row.columns.find(filter_col);
                if (it != row.columns.end()) {
                    std::string val = it->second;
                    bool match = false;
                    try {
                        double row_num = std::stod(val);
                        double filter_num = std::stod(filter_val);
                        if (filter_op == ">") match = (row_num > filter_num);
                        else if (filter_op == "<") match = (row_num < filter_num);
                        else if (filter_op == "=" || filter_op == "==") match = (row_num == filter_num);
                    } catch (...) {
                        if (filter_op == "=" || filter_op == "==") match = (val == filter_val);
                    }
                    if (match) filtered_rows.push_back(row);
                }
            }
        }

        if (!order_col.empty()) {
            std::sort(filtered_rows.begin(), filtered_rows.end(), [&](const Row& a, const Row& b) {
                std::string val_a = a.columns.count(order_col) ? a.columns.at(order_col) : "";
                std::string val_b = b.columns.count(order_col) ? b.columns.at(order_col) : "";
                try {
                    return std::stod(val_a) < std::stod(val_b);
                } catch (...) {
                    return val_a < val_b;
                }
            });
        }

        for (size_t i = 0; i < select_cols.size(); ++i) {
            std::cout << select_cols[i] << (i + 1 == select_cols.size() ? "" : "\t");
        }
        std::cout << "\n----------------------------------------\n";

        for (const auto& row : filtered_rows) {
            for (size_t i = 0; i < select_cols.size(); ++i) {
                auto it = row.columns.find(select_cols[i]);
                std::string val = (it != row.columns.end()) ? it->second : "NULL";
                std::cout << val << (i + 1 == select_cols.size() ? "" : "\t");
            }
            std::cout << "\n";
        }
        std::cout << "(" << filtered_rows.size() << " rows returned)\n";
    }
};

int main(int argc, char* argv[]) {
    Table table;
    if (!table.load_csv("data/sample.csv")) {
        std::cerr << "Failed to load data/sample.csv\n";
        return 1;
    }

    std::string query = "SELECT name, age, department WHERE age > 25 ORDER BY name";
    if (argc > 1) {
        query = argv[1];
    }

    std::cout << "Executing query: " << query << "\n\n";
    table.execute_query(query);

    return 0;
}

            rows.push_back(row);
        }
        return true;
    }
