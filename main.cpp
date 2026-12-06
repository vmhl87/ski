#include <iostream>
#include <cstring>
#include <string>
#include <chrono>

#include "ski.cpp"
#include "lambda.cpp"

void demo() {
	std::cout << "\nFactorial:\n";

	{
		term_t Y_lam = lambda_from_str("(Lf.(Lx.f(x x))(Lx.f(x x)))");
		node_t Y = reduce(Y_lam);

		term_t fact_lam = lambda_from_str(
			"(Li.(Lj.[<] j 2 (1) ([*] j (i ([-] j 1)))))");
		node_t fact = reduce(fact_lam);

		std::cout << " Y = " << print(Y_lam) << " -> " << print(Y) << '\n';
		std::cout << " fact = " << print(fact_lam) << " -> "
			<< print(fact) << "\n\n";

		node_t yf4 = new_node(new_node(clone(Y), clone(fact)), new_node(4));
		reduce(yf4);

		std::cout << " Y fact 4 = "<< print(yf4) << '\n';

		node_t yf8 = new_node(new_node(clone(Y), clone(fact)), new_node(8));
		reduce(yf8);

		std::cout << " Y fact 8 = "<< print(yf8) << '\n';

		node_t yf10 = new_node(new_node(clone(Y), clone(fact)), new_node(10));
		reduce(yf10);

		std::cout << " Y fact 10 = "<< print(yf10) << "\n\n";

		cleanup(Y_lam);
		cleanup(fact_lam);
		cleanup_nodes();
	};

	std::cout << "Fibonacci Numbers:\n";

	{
		term_t Y_lam = lambda_from_str("(Lf.(Lx.f(x x))(Lx.f(x x)))");
		node_t Y = reduce(Y_lam);

		term_t fib_lam = lambda_from_str(
			"(Li.(Lj.[<] j 2 (1) ([+] (i ([-] j 1)) (i ([-] j 2)))))");
		node_t fib = reduce(fib_lam);

		std::cout << " Y = " << print(Y_lam) << " -> " << print(Y) << '\n';
		std::cout << " fib = " << print(fib_lam) << " -> "
			<< print(fib) << "\n\n";

		node_t yf0 = new_node(new_node(clone(Y), clone(fib)), new_node(0));
		reduce(yf0);

		std::cout << " Y fib 0 = "<< print(yf0) << '\n';

		node_t yf1 = new_node(new_node(clone(Y), clone(fib)), new_node(1));
		reduce(yf1);

		std::cout << " Y fib 1 = "<< print(yf1) << '\n';

		node_t yf2 = new_node(new_node(clone(Y), clone(fib)), new_node(2));
		reduce(yf2);

		std::cout << " Y fib 2 = "<< print(yf2) << '\n';

		node_t yf3 = new_node(new_node(clone(Y), clone(fib)), new_node(3));
		reduce(yf3);

		std::cout << " Y fib 3 = "<< print(yf3) << '\n';

		node_t yf4 = new_node(new_node(clone(Y), clone(fib)), new_node(4));
		reduce(yf4);

		std::cout << " Y fib 4 = "<< print(yf4) << '\n';

		node_t yf6 = new_node(new_node(clone(Y), clone(fib)), new_node(6));
		reduce(yf6);

		std::cout << " Y fib 6 = "<< print(yf6) << '\n';

		node_t yf10 = new_node(new_node(clone(Y), clone(fib)), new_node(10));
		reduce(yf10);

		std::cout << " Y fib 10 = "<< print(yf10) << '\n';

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

	while (true) {
		std::cout << "> "; std::flush(std::cout);
		std::string s; std::getline(std::cin, s);
		if (s == "exit" || s == "") break;
		if (s == "demo") {
			demo();
			return 0;
		}
		term_t expr_lam = lambda_from_str(s);
		node_t expr = reduce(expr_lam);
		std::cout << print(expr) << " -> "; std::flush(std::cout);
		reduce(expr);
		std::cout << print(expr) << '\n';
		cleanup(expr_lam);
		cleanup_nodes();
	}
}
