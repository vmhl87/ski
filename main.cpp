#include <iostream>
#include <cstring>
#include <string>
#include <chrono>

#include "ski.cpp"
#include "lambda.cpp"

void demo() {
	std::cout << "\nFactorial:\n";

	{
		term_t Z_lam = lambda_from_str("(Lf.(Lx.f(Lv.x x v))(Lx.f(Lv.x x v)))");
		node_t Z = reduce(Z_lam);

		term_t fact_lam = lambda_from_str(
			"(Li.(Lj.[<] j 2 (1) ([*] j (i ([-] j 1)))))");
		node_t fact = reduce(fact_lam);

		std::cout << " Z = " << print(Z_lam) << " -> " << print(Z) << '\n';
		std::cout << " fact = " << print(fact_lam) << " -> "
			<< print(fact) << '\n';

		std::cout << " Z fact 4 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fact)), new_node(4))
		)) << '\n';

		std::cout << " Z fact 8 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fact)), new_node(8))
		)) << '\n';

		std::cout << " Z fact 10 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fact)), new_node(10))
		)) << "\n\n";

		cleanup(Z_lam);
		cleanup(fact_lam);
		cleanup_nodes();
	};

	std::cout << "Fibonacci Numbers:\n";

	{
		term_t Z_lam = lambda_from_str("(Lf.(Lx.f(Lv.x x v))(Lx.f(Lv.x x v)))");
		node_t Z = reduce(Z_lam);

		term_t fib_lam = lambda_from_str(
			"(Li.(Lj.[<] j 2 (1) ([+] (i ([-] j 1)) (i ([-] j 2)))))");
		node_t fib = reduce(fib_lam);

		std::cout << " Z = " << print(Z_lam) << " -> " << print(Z) << '\n';
		std::cout << " fib = " << print(fib_lam) << " -> "
			<< print(fib) << '\n';

		std::cout << " Z fib 0 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fib)), new_node(0))
		)) << '\n';

		std::cout << " Z fib 1 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fib)), new_node(1))
		)) << '\n';

		std::cout << " Z fib 2 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fib)), new_node(2))
		)) << '\n';

		std::cout << " Z fib 3 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fib)), new_node(3))
		)) << '\n';

		std::cout << " Z fib 4 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fib)), new_node(4))
		)) << '\n';

		std::cout << " Z fib 6 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fib)), new_node(6))
		)) << '\n';

		std::cout << " Z fib 10 = "<< print(reduce(
			new_node(new_node(clone(Z), clone(fib)), new_node(10))
		)) << '\n';

		cleanup(Z_lam);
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
		expr = reduce(expr);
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
		expr = reduce(expr);
		auto t4 = std::chrono::steady_clock::now();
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
				t4 - t3).count();
			auto ms = std::chrono::duration<double, std::milli>(
				t4 - t3).count();
			std::cout << "reduce: " << ns << " (" << ms << " ms)\n";
		};

		cleanup(expr_lam);
		cleanup_nodes();
		return 0;
	}

	while (true) {
		std::string s; std::getline(std::cin, s);
		if (s == "exit" || s == "") break;
		if (s == "demo") {
			demo();
			return 0;
		}
		term_t expr_lam = lambda_from_str(s);
		node_t expr = reduce(expr_lam);
		std::cout << print(expr) << " -> "; std::flush(std::cout);
		expr = reduce(expr);
		std::cout << print(expr) << '\n';
		cleanup(expr_lam);
		cleanup_nodes();
	}
}
