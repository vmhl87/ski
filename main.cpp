#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <chrono>
#include <ranges>

#include "ski.cpp"
#include "lambda.cpp"

#include <termios.h>
#include <unistd.h>

struct TerminalRawMode {
    termios orig_termios;

    TerminalRawMode() {
        tcgetattr(STDIN_FILENO, &orig_termios);
        termios raw = orig_termios;

        raw.c_lflag &= ~(ICANON | ECHO);

        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;

        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    ~TerminalRawMode() {
        tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
    }
};

std::string getline_interactive(std::string prompt) {
	TerminalRawMode raw_mode;

	std::string ret;
	int pos = 0;

	std::cout << prompt;
	std::flush(std::cout);

	char c;
	bool vim = false;

    while (std::cin.get(c)) {
		if (c == 0x04) {
			std::cout << '\n';
			return "__EOF__";
		}

		if (c == '\n') {
			std::cout << '\n';
			return ret;
		}

		for (int i=0; i<pos; i++) std::cout << '\b';
		std::cout << ret;
		for (int i=0; i<ret.length(); i++) std::cout << "\b \b";

		if (vim) {
			if (c == 'i') {
				vim = false;
			} else if (c == 'I') {
				pos = 0;
				vim = false;
			} else if (c == 'a') {
				if (pos < ret.size()) ++pos;
				vim = false;
			} else if (c == 'A') {
				pos = ret.length();
				vim = false;
			} else if (c == '0') {
				pos = 0;
			} else if (c == '$') {
				pos = ret.length();
			} else if (c == 'h') {
				if (pos > 0) --pos;
			} else if (c == 'l') {
				if (pos < ret.size()) ++pos;
			} else if (c == 'j') {
				pos = ret.length();
			} else if (c == 'k') {
				pos = 0;
			} else if (c == '\n') {
				std::cout << '\n';
				return ret;
			}
		} else if (c == 0x7F || c == 0x08) {
			if (pos) --pos, ret.erase(pos, 1);
		} else if (c == 0x1B) {
			std::cout << ret;
			for (int i=0; i<ret.length(); i++) std::cout << '\b';
			for (int i=0; i<pos; i++) std::cout << ret[i];
			std::flush(std::cout);

			if (!std::cin.get(c)) return "";

			for (int i=0; i<pos; i++) std::cout << '\b';
			std::cout << ret;
			for (int i=0; i<ret.length(); i++) std::cout << "\b \b";

			if (c == '[') {
				if (!std::cin.get(c)) return "";
				if (c == 'D') {
					if (pos > 0) --pos;
				} else if (c == 'C') {
					if (pos < ret.size()) ++pos;
				} else if (c == 'A') pos = 0;
				else if (c == 'B') pos = ret.length();
			} else if (c == 'h') {
				vim = true;
				if (pos > 0) --pos;
			} else if (c == 'l') {
				vim = true;
				if (pos < ret.size()) ++pos;
			} else if (c == 'j' || c == '$') {
				vim = true;
				pos = ret.length();
			} else if (c == 'k' || c == '0') {
				vim = true;
				pos = 0;
			}

		} else ret.insert(pos, 1, c), ++pos;

		std::cout << ret;
		for (int i=0; i<ret.length(); i++) std::cout << '\b';
		for (int i=0; i<pos; i++) std::cout << ret[i];
		std::flush(std::cout);
    }

	return "__EOF__";
}

void demo() {
	std::cout << "\nFactorial:\n";

	{
		term_t Y_lam = lambda_from_str("f. (x.f(x x)) (x.f(x x))");
		node_t Y = reduce(Y_lam);

		term_t fact_lam = lambda_from_str(
			"fact. (x.(x < 2) 1 (x * (fact (x - 1))))");
		node_t fact = reduce(fact_lam);

		std::cout << " Y = " << print(Y_lam) << " -> " << print(Y) << '\n'
		<< " fact = " << print(fact_lam) << " -> " << print(fact) << "\n\n";

		std::cout << " Y fact 4 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fact)), new_node(4)), true))
		<< '\n';

		std::cout << " Y fact 8 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fact)), new_node(8)), true))
		<< '\n';

		std::cout << " Y fact 10 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fact)), new_node(10)), true))
		<< "\n\n";

		cleanup(Y_lam);
		cleanup(fact_lam);
		cleanup_nodes();
	};

	std::cout << "Fibonacci Numbers:\n";

	{
		term_t Y_lam = lambda_from_str("f. (x.f(x x)) (x.f(x x))");
		node_t Y = reduce(Y_lam);

		term_t fib_lam = lambda_from_str(
			"fib. (x.(x < 2) 1 ((fib (x - 1)) + (fib (x - 2))))");
		node_t fib = reduce(fib_lam);

		std::cout << " Y = " << print(Y_lam) << " -> " << print(Y) << '\n'
		<< " fib = " << print(fib_lam) << " -> " << print(fib) << "\n\n";

		std::cout << " Y fib 0 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(0)), true))
		<< '\n';

		std::cout << " Y fib 1 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(1)), true))
		<< '\n';

		std::cout << " Y fib 2 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(2)), true))
		<< '\n';

		std::cout << " Y fib 3 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(3)), true))
		<< '\n';

		std::cout << " Y fib 4 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(4)), true))
		<< '\n';

		std::cout << " Y fib 6 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(6)), true))
		<< '\n';

		std::cout << " Y fib 10 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(10)), true))
		<< '\n';

		cleanup(Y_lam);
		cleanup(fib_lam);
		cleanup_nodes();
	};
}

int main(int argc, char **argv) {
	if (argc == 2 && std::strcmp(argv[1], "-ski") == 0) {
		std::cerr << "no file provided\n";
		return 1;
	}

	if (argc == 3 && std::strcmp(argv[1], "-ski") == 0) {
		std::ifstream file(argv[2]);
		if (!file.is_open()) {
			std::cerr << "failed to open file\n";
			return 1;
		}

		std::ostringstream buffer;
		buffer << file.rdbuf();
		std::string s = buffer.str();

		auto t1 = std::chrono::steady_clock::now();
		node_t expr = ski_from_str(s);
		auto t2 = std::chrono::steady_clock::now();
		reduce(expr, true);
		auto t3 = std::chrono::steady_clock::now();
		if (expr != NULL && expr->s != Unit) std::cout << print(expr);
		std::cout << '\n';

		{
			auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
				t2 - t1).count();
			auto ms = std::chrono::duration<double, std::milli>(
				t2 - t1).count();
			std::cout << "parse: " << ns << " (" << ms << " ms)\n";
		};
		{
			auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
				t3 - t2).count();
			auto ms = std::chrono::duration<double, std::milli>(
				t3 - t2).count();
			std::cout << "reduce: " << ns << " (" << ms << " ms)\n";
		};

		return 0;
	}

	if (argc == 2 && std::strcmp(argv[1], "-lam") == 0) {
		std::cerr << "no file provided\n";
		return 1;
	}

	if (argc == 3 && std::strcmp(argv[1], "-lam") == 0) {
		std::ifstream file(argv[2]);
		if (!file.is_open()) {
			std::cerr << "failed to open file\n";
			return 1;
		}

		std::ostringstream buffer;
		buffer << file.rdbuf();
		std::string s = buffer.str();

		auto t1 = std::chrono::steady_clock::now();
		term_t expr_lam = lambda_from_str(s);
		auto t2 = std::chrono::steady_clock::now();
		node_t expr = reduce(expr_lam);
		auto t3 = std::chrono::steady_clock::now();
		expr = reduce(expr, true);
		auto t4 = std::chrono::steady_clock::now();
		if (expr != NULL && expr->s != Unit) std::cout << print(expr);
		std::cout << '\n';

		{
			auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
				t2 - t1).count();
			auto ms = std::chrono::duration<double, std::milli>(
				t2 - t1).count();
			std::cout << "parse: " << ns << " (" << ms << " ms)\n";
		};
		{
			auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
				t3 - t2).count();
			auto ms = std::chrono::duration<double, std::milli>(
				t3 - t2).count();
			std::cout << "lower: " << ns << " (" << ms << " ms)\n";
		};
		{
			auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
				t4 - t3).count();
			auto ms = std::chrono::duration<double, std::milli>(
				t4 - t3).count();
			std::cout << "reduce: " << ns << " (" << ms << " ms)\n";
		};

		return 0;
	}

	if (argc == 2 && std::strcmp(argv[1], "-low") == 0) {
		std::cerr << "no file provided\n";
		return 1;
	}

	if (argc == 3 && std::strcmp(argv[1], "-low") == 0) {
		std::ifstream file(argv[2]);
		if (!file.is_open()) {
			std::cerr << "failed to open file\n";
			return 1;
		}

		std::ostringstream buffer;
		buffer << file.rdbuf();
		std::string s = buffer.str();

		term_t expr_lam = lambda_from_str(s);
		node_t expr = reduce(expr_lam);
		std::cout << print(expr) << '\n';
		return 0;
	}

	std::vector<std::pair<string_index_t, node_t>> context;

	while (true) {
		std::string s = getline_interactive("> ");

		if (s == "__EOF__") break;
		if (s == "exit") break;
		if (s == "demo") {
			demo();
			return 0;
		}

		if (s.starts_with("let ") && is_alpha(s[4])) {
			size_t idx = 5;
			while (idx < s.length() && is_alphanumeric(s[idx])) idx++;

			if (idx <= s.length()-2 && s[idx] == ' ' && s[idx+1] == '=') {
				string_index_t varname = index_of(s.substr(4, idx-4));
				term_t expr_lam = lambda_from_str(s.substr(idx+2));
				std::cout << at_index(varname) << " = " << print(expr_lam)
				<< "\n\n";
				if (expr_lam == NULL) continue;
				std::erase_if(context,
						[varname](auto x) { return x.first == varname; });
				for (const auto& [v, e] : context) if (uses_var(expr_lam, v))
					expr_lam = new term(v, expr_lam);
				node_t expr = reduce(expr_lam);
				if (expr != NULL)
					for (const auto& [v, e] : context | std::views::reverse)
						if (uses_var(expr_lam, v))
							expr = new_node(expr, clone_nr(e));
				expr = reduce(expr, false);
				if (expr != NULL) context.push_back({ varname, expr });
				continue;
			}
		}

		term_t expr_lam = lambda_from_str(s);

		if (expr_lam != NULL)
			for (const auto& [v, e] : context) if (uses_var(expr_lam, v))
				expr_lam = new term(v, expr_lam);

		node_t expr = reduce(expr_lam);

		if (expr != NULL)
			for (const auto& [v, e] : context | std::views::reverse)
				if (uses_var(expr_lam, v)) expr = new_node(expr, clone_nr(e));

		expr = reduce(expr, true);
		if (expr == NULL || expr->s != Unit)
			std::cout << print(expr) << "\n\n";
		else std::cout << '\n';
	}
}
