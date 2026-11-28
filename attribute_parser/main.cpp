#include <format>
#include <string_view>
#include <utility>
#include <stack>
#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>

void parse_N_Q(const std::string& line, int& N, int& Q)
{
    std::istringstream ss{ line };

    ss >> N;
    ss >> Q;
}

void read_lines(
    std::istream& is,
    int n,
    std::vector<std::string>& lines
)
{
    std::string line;

    for(int i = 0; i < n; ++i)
    {
        std::getline(is, line);
        lines.push_back(std::move(line));
    }
}

void read_input(
    std::istream& is, 
    std::vector<std::string>& tags,
    std::vector<std::string>& queries
)
{
    std::string line;
    std::getline(is, line);

    int N, Q;
    parse_N_Q(line, N, Q);

    tags.reserve(N);
    queries.reserve(Q);

    read_lines(is, N, tags);
    read_lines(is, Q, queries);
}

std::vector<std::string_view> 
split_line(
    std::string_view text
)
{
    std::vector<std::string_view> words;

    auto start = text.find_first_not_of(' ');

    while (start != std::string_view::npos) {
        auto end = text.find(' ', start);
        if (end == std::string_view::npos) {
            words.push_back(text.substr(start));
            break;
        }

        words.push_back(text.substr(start, end - start));
        start = text.find_first_not_of(' ', end);
    }

    return words;
}

void parse_opening_tag_line(
    const std::string_view line,
    std::string_view& tag_name,
    std::map<std::string_view, std::string_view>& tag_attrs
)
{
    std::vector<std::string_view> parts = split_line(line);

    tag_name = parts[0]; // leading and ending angle brackets already removed
        
    if(parts.size() == 1) return; // no attributes only tag name

    for(std::size_t i = 1; i < parts.size(); i += 3) {
        tag_attrs[parts[i + 0]] = parts[i + 2];
    }
}

void print_attrs(
    const std::map<std::string, std::string_view>& attrs
)
{
    for(auto& [key, value] : attrs) {
        std::cout << key << " : " << value << '\n';
    }
}

void process_tag_lines(
    const std::vector<std::string>& tag_lines, 
    std::map<std::string, std::string_view>& attrs
)
{
    std::stack<std::string> stack;

    for(auto& line : tag_lines) {
        std::string_view line_sv{ line };

        if(line_sv.starts_with("</")) {
            // it is a closing tag </tag1>
            stack.pop();
            continue;
        }

        // it is an opening tag <tag1>

        line_sv.remove_prefix(1);
        line_sv.remove_suffix(1);

        // now is not <tag1> but just tag1

        std::string_view tag_name;
        std::map<std::string_view, std::string_view> tag_attrs;

        parse_opening_tag_line(line_sv, tag_name, tag_attrs);

        std::string tag_path;

        if(stack.empty())
            tag_path = tag_name;
        else
            tag_path = std::format("{}.{}", stack.top(), tag_name);

        for(auto [attr_name, attr_value] : tag_attrs) {
            auto attr_path = std::format("{}~{}", tag_path, attr_name);
            
            attr_value.remove_prefix(1);
            attr_value.remove_suffix(1);

            attrs[attr_path] = attr_value;
        }

        stack.push(tag_path);
    }
}

void process_query_lines(
    const std::vector<std::string>& query_lines, 
    const std::map<std::string, std::string_view>& attrs
)
{
    for(auto& query : query_lines) {
        if(auto f = attrs.find(query); f == attrs.end())
            std::cout << "Not Found!" << '\n';
        else
            std::cout << f->second << '\n';
    }
}

void do_work(
    std::istream& is
)
{
    std::vector<std::string> tag_lines;
    std::vector<std::string> query_lines;

    read_input(is, tag_lines, query_lines);

    std::map<std::string, std::string_view> attrs;

    process_tag_lines(tag_lines, attrs);
    //print_attrs(attrs);
    process_query_lines(query_lines, attrs);
}

int main(int argc, char* argv[])
{
    std::system("cls");

    if(argc == 1) {
        do_work(std::cin);
    }
    else {
        std::ifstream is{ argv[1] };

        if(!is)
        {
            std::cerr << "Could not open file: " << argv[1] << '\n';
            return 1;
        }

        do_work(is);
    }
}
