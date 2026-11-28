#include "attribute_parser.hpp"

#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

void require(bool condition, const std::string& message)
{
    if(!condition) {
        throw std::runtime_error(message);
    }
}

class CoutCapture {
public:
    CoutCapture()
        : previous_buffer_{ std::cout.rdbuf(output_.rdbuf()) }
    {
    }

    ~CoutCapture()
    {
        std::cout.rdbuf(previous_buffer_);
    }

    std::string str() const
    {
        return output_.str();
    }

private:
    std::ostringstream output_;
    std::streambuf* previous_buffer_;
};

void test_parse_N_Q()
{
    int n = 0;
    int q = 0;

    parse_N_Q("4 3", n, q);

    require(n == 4 && q == 3, "parse_N_Q should parse both counts");
}

void test_read_lines()
{
    std::istringstream input{ "one\ntwo\n" };
    std::vector<std::string> lines{ "existing" };

    read_lines(input, 2, lines);

    require(
        lines == std::vector<std::string>{ "existing", "one", "two" },
        "read_lines should append the requested lines"
    );
}

void test_read_input()
{
    std::istringstream input{
        "2 1\n<tag1>\n</tag1>\ntag1~value\n"
    };
    std::vector<std::string> tags;
    std::vector<std::string> queries;

    read_input(input, tags, queries);

    require(
        tags == std::vector<std::string>{ "<tag1>", "</tag1>" },
        "read_input should read the declared tag lines"
    );
    require(
        queries == std::vector<std::string>{ "tag1~value" },
        "read_input should read the declared query lines"
    );
}

void test_split_line()
{
    const auto parts = split_line("  tag   attr = \"value\"  ");

    require(
        parts == std::vector<std::string_view>{
            "tag", "attr", "=", "\"value\""
        },
        "split_line should skip repeated and surrounding spaces"
    );
}

void test_parse_opening_tag_line()
{
    const std::string line = "tag attr = \"value\"";
    std::string_view tag_name;
    std::map<std::string_view, std::string_view> attrs;

    parse_opening_tag_line(line, tag_name, attrs);

    require(tag_name == "tag", "opening tag parser should return the tag name");
    require(
        attrs.at("attr") == "\"value\"",
        "opening tag parser should return the quoted attribute value"
    );
}

void test_print_attrs()
{
    const std::map<std::string, std::string_view> attrs{
        { "b", "two" },
        { "a", "one" }
    };
    CoutCapture capture;

    print_attrs(attrs);

    require(
        capture.str() == "a : one\nb : two\n",
        "print_attrs should print attributes in map order"
    );
}

void test_process_tag_lines()
{
    const std::vector<std::string> tag_lines{
        "<a x = \"1\">",
        "<b y = \"2\">",
        "</b>",
        "</a>"
    };
    std::map<std::string, std::string_view> attrs;

    process_tag_lines(tag_lines, attrs);

    require(attrs.at("a~x") == "1", "root attribute path should be recorded");
    require(
        attrs.at("a.b~y") == "2",
        "nested attribute path should include its parent tag"
    );
}

void test_process_query_lines()
{
    const std::vector<std::string> queries{ "a~x", "missing" };
    const std::map<std::string, std::string_view> attrs{ { "a~x", "1" } };
    CoutCapture capture;

    process_query_lines(queries, attrs);

    require(
        capture.str() == "1\nNot Found!\n",
        "process_query_lines should print values or Not Found"
    );
}

void test_do_work()
{
    std::istringstream input{
        "2 2\n"
        "<a x = \"1\">\n"
        "<b y = \"2\">\n"
        "a~x\n"
        "a.b~y\n"
    };
    CoutCapture capture;

    do_work(input);

    require(
        capture.str() == "1\n2\n",
        "do_work should parse input and answer queries"
    );
}

} // namespace

int main()
{
    try {
        test_parse_N_Q();
        test_read_lines();
        test_read_input();
        test_split_line();
        test_parse_opening_tag_line();
        test_print_attrs();
        test_process_tag_lines();
        test_process_query_lines();
        test_do_work();
    }
    catch(const std::exception& error) {
        std::cerr << "Test failure: " << error.what() << '\n';
        return 1;
    }
}
