#include <iostream>
#include <cstring>
#include <string>
#include <chrono>
#include <ranges>

#include "ski.cpp"
#include "lambda.cpp"

void demo() {
	std::cout << "\nFactorial:\n";

	{
		term_t Y_lam = lambda_from_str("f. (x.f(x x)) (x.f(x x))");
		node_t Y = reduce(Y_lam);

		term_t fact_lam = lambda_from_str(
			"fact. (x.[<] x 2 (1) ([*] x (fact ([-] x 1))))");
		node_t fact = reduce(fact_lam);

		std::cout << " Y = " << print(Y_lam) << " -> " << print(Y) << '\n'
		<< " fact = " << print(fact_lam) << " -> " << print(fact) << "\n\n";

		std::cout << " Y fact 4 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fact)), new_node(4))))
		<< '\n';

		std::cout << " Y fact 8 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fact)), new_node(8))))
		<< '\n';

		std::cout << " Y fact 10 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fact)), new_node(10))))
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
			"fib. (x.[<] x 2 (1) ([+] (fib ([-] x 1)) (fib ([-] x 2))))");
		node_t fib = reduce(fib_lam);

		std::cout << " Y = " << print(Y_lam) << " -> " << print(Y) << '\n'
		<< " fib = " << print(fib_lam) << " -> " << print(fib) << "\n\n";

		std::cout << " Y fib 0 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(0))))
		<< '\n';

		std::cout << " Y fib 1 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(1))))
		<< '\n';

		std::cout << " Y fib 2 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(2))))
		<< '\n';

		std::cout << " Y fib 3 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(3))))
		<< '\n';

		std::cout << " Y fib 4 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(4))))
		<< '\n';

		std::cout << " Y fib 6 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(6))))
		<< '\n';

		std::cout << " Y fib 10 = "
		<< print(reduce(new_node(new_node(clone(Y), clone(fib)), new_node(10))))
		<< '\n';

		cleanup(Y_lam);
		cleanup(fib_lam);
		cleanup_nodes();
	};
}

int main(int argc, char **argv) {
	if (argc == 2 && std::strcmp(argv[1], "-ski") == 0) {
		std::string s; std::getline(std::cin, s);
		auto t1 = std::chrono::steady_clock::now();
		node_t expr = ski_from_str(s);
		auto t2 = std::chrono::steady_clock::now();
		reduce(expr);
		auto t3 = std::chrono::steady_clock::now();
		std::cout << print(expr) << '\n';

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

		cleanup_nodes();
		return 0;
	}

	if (argc == 2 && std::strcmp(argv[1], "-lam") == 0) {
		std::string s; std::getline(std::cin, s);
		auto t1 = std::chrono::steady_clock::now();
		term_t expr_lam = lambda_from_str(s);
		auto t2 = std::chrono::steady_clock::now();
		node_t expr = reduce(expr_lam);
		auto t3 = std::chrono::steady_clock::now();
		cleanup(expr_lam);
		auto t4 = std::chrono::steady_clock::now();
		reduce(expr);
		auto t5 = std::chrono::steady_clock::now();
		std::cout << print(expr) << '\n';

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
				t5 - t4).count();
			auto ms = std::chrono::duration<double, std::milli>(
				t5 - t4).count();
			std::cout << "reduce: " << ns << " (" << ms << " ms)\n";
		};

		cleanup_nodes();
		return 0;
	}

	std::vector<std::pair<string_index_t, node_t>> context;

	while (true) {
		std::cout << "> "; std::flush(std::cout);
		std::string s; std::getline(std::cin, s);

		if (s == "exit" || s == "") {
			std::cout << '\n';
			break;
		}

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
				for (const auto& [v, e] : context)
					expr_lam = new term(v, expr_lam);
				node_t expr = reduce(expr_lam);
				if (expr != NULL)
					for (const auto& [v, e] : context | std::views::reverse)
						expr = new_node(expr, clone(e));
				context.push_back({ varname, reduce(expr) });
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
				if (uses_var(expr_lam, v)) expr = new_node(expr, clone(e));

		std::cout << print(expr) << " -> "; std::flush(std::cout);
		std::cout << print(reduce(expr)) << "\n\n";
	}
}
