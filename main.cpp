#include <iostream>
#include <string>
#include <chrono>

#include "ski.cpp"
#include "lambda.cpp"

int main() {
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
		auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t2 - t1).count();
		auto ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
		std::cout << "parse: " << ns << " (" << ms << " ms)\n";
	};
	{
		auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t3 - t2).count();
		auto ms = std::chrono::duration<double, std::milli>(t3 - t2).count();
		std::cout << "lower: " << ns << " (" << ms << " ms)\n";
	};
	{
		auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(t3 - t2).count();
		auto ms = std::chrono::duration<double, std::milli>(t4 - t3).count();
		std::cout << "reduce: " << ns << " (" << ms << " ms)\n";
	};

	clear_node_cache();
	cleanup(expr_lam);
}
