#pragma once

#include <iosfwd>
#include <map>
#include <string>
#include <string_view>
#include <vector>

void parse_N_Q(const std::string& line, int& N, int& Q);

void read_lines(
    std::istream& is,
    int n,
    std::vector<std::string>& lines
);

void read_input(
    std::istream& is,
    std::vector<std::string>& tags,
    std::vector<std::string>& queries
);

std::vector<std::string_view> split_line(std::string_view text);

void parse_opening_tag_line(
    std::string_view line,
    std::string_view& tag_name,
    std::map<std::string_view, std::string_view>& tag_attrs
);

void print_attrs(const std::map<std::string, std::string_view>& attrs);

void process_tag_lines(
    const std::vector<std::string>& tag_lines,
    std::map<std::string, std::string_view>& attrs
);

void process_query_lines(
    const std::vector<std::string>& query_lines,
    const std::map<std::string, std::string_view>& attrs
);

void do_work(std::istream& is);
