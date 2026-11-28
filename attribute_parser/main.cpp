#include <utility>
#include <stack>
#include <iostream>
#include <cstdlib>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>

namespace abc {
    bool starts_with(
        const std::string& s,
        const std::string& w
    )
    {
        return s.compare(0, w.size(), w) == 0;
    }

    bool ends_with(
        const std::string& s,
        const std::string& w
    )
    {
        return 
            s.size() >= w.size() 
            and
            s.compare(s.size() - w.size(), w.size(), w) == 0
            ;
    }
}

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

void split_line(
    const std::string& line,
    std::vector<std::string>& parts
)
{
    std::stringstream ss{ line };

    std::string part;

    while(ss >> part)
        parts.push_back(std::move(part));
}

void parse_opening_tag_line(
    const std::string& line,
    std::string& tag_name,
    std::map<std::string, std::string>& tag_attrs
)
{
    std::vector<std::string> parts;

    split_line(line, parts);

    if(parts.size() == 1) {
        // <tag1> remove leading and ending angle brackets
        tag_name = parts[0].substr(1, parts[0].size() - 2);
        return;
    }

    // <tag1 attr = "xxx"> remove only leading bracket
    tag_name = parts[0].substr(1);

    for(std::size_t i = 1; i < parts.size(); i += 3) {
        tag_attrs[parts[i + 0]] = parts[i + 2];
    }
}

void print_attrs(
    const std::map<std::string, std::string>& attrs
)
{
    for(auto& [key, value] : attrs) {
        std::cout << key << " : " << value << '\n';
    }
}

void process_tag_lines(
    const std::vector<std::string>& tag_lines, 
    std::map<std::string, std::string>& attrs
)
{
    std::stack<std::string> stack;

    for(auto& line : tag_lines)
    {
        //if(line.compare(0, 2, "</") == 0)
        //if(line.starts_with("</"))
        if(abc::starts_with(line, "</"))
        {
            stack.pop();
            continue;
        }

        std::string tag_name;
        std::map<std::string, std::string> tag_attrs;

        parse_opening_tag_line(line, tag_name, tag_attrs);

        std::string tag_path;

        if(stack.empty())
            tag_path = tag_name;
        else
            tag_path = stack.top() + "." + tag_name;

        stack.push(tag_path);

        for(auto& [attr_name, attr_value] : tag_attrs)
        {
            auto attr_path = tag_path + "~" + attr_name;
            attrs[attr_path] = abc::ends_with(attr_value, ">") ?
                attr_value.substr(1, attr_value.size() - 3) :
                attr_value.substr(1, attr_value.size() - 2)
            ;
        }
    }
}

void process_query_lines(
    const std::vector<std::string>& query_lines, 
    const std::map<std::string, std::string>& attrs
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
    std::vector<std::string> tags, queries;

    read_input(is, tags, queries);

    std::map<std::string, std::string> attrs;

    process_tag_lines(tags, attrs);
    //print_attrs(attrs);
    process_query_lines(queries, attrs);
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
