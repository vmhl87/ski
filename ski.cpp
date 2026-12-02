#include <vector>
#include <string>

enum symbol_t {
	None,
	S,
	K,
	I,
	Integer,
	Plus,
	Minus,
	Times,
	Divide,
	Mod,
	Less,
	LessEq,
	Equal,
	NotEq,
	GreaterEq,
	Greater,
	END,
};

struct node {
	int32_t left, right;
	symbol_t s;
	int32_t val;
};

std::vector<node> node_cache;
void clear_node_cache() { node_cache.clear(); }

typedef int32_t node_t;

node_t new_node(node_t left, node_t right) {
	node_cache.push_back({ left, right, None, 0 });
	return node_cache.size() - 1;
}

node_t new_node(symbol_t sym) {
	node_cache.push_back({ -1, -1, sym, 0 });
	return node_cache.size() - 1;
}

node_t new_node(int32_t val) {
	node_cache.push_back({ -1, -1, Integer, val });
	return node_cache.size() - 1;
}

node_t new_node(bool val) {
	if (val) node_cache.push_back({ -1, -1, K, 0 });
	else node_cache.push_back({
		new_node(S), new_node(K),
		None, 0,
	});
	return node_cache.size() - 1;
}

namespace PRINT_SKI {
	std::string print(symbol_t s) {
		if (s == S) return "S";
		else if (s == K) return "K";
		else if (s == I) return "I";
		else if (s == Plus) return "[+]";
		else if (s == Minus) return "[-]";
		else if (s == Times) return "[*]";
		else if (s == Divide) return "[/]";
		else if (s == Mod) return "[%]";
		else if (s == Less) return "[<]";
		else if (s == LessEq) return "[<=]";
		else if (s == Equal) return "[==]";
		else if (s == NotEq) return "[!=]";
		else if (s == GreaterEq) return "[>=]";
		else if (s == Greater) return "[>]";
		else return "{??}";
	}

	std::string print(node_t n);

	std::string print_right(node_t n) {
		if (n == -1) return "()";
		node &N = node_cache[n];
		if (N.s == None) return "(" + print(n) + ")";
		else return print(n);
	}

	std::string print(node_t n) {
		if (n == -1) return "()";
		node &N = node_cache[n];
		if (N.s == None) return print(N.left) + print_right(N.right);
		else if (N.s == Integer) return "[" + std::to_string(N.val) + "]";
		else return print(N.s);
	}
};

using namespace PRINT_SKI;

namespace PARSE_SKI {
	bool is_alpha(char c) {
		return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
	}

	bool is_numeric(char c) {
		return '0' <= c && c <= '9';
	}

	bool is_alphanumeric(char c) {
		return is_alpha(c) || is_numeric(c) || c == '_';
	}

	bool match(std::string str, size_t i, std::string pattern) {
		if (str.length() < pattern.length() + i) return false;

		for (size_t j=0; j<pattern.length(); j++)
			if (str[i+j] != pattern[j]) return false;

		return true;
	}

	bool match_2(std::string str, size_t i, std::string pattern) {
		return match(str, i, pattern + ' ') ||
			match(str, i, pattern + '(') ||
			match(str, i, pattern + ')');
	}

	bool match_int(std::string str, size_t i, int *res) {
		if (str[i] != '[') return false;

		size_t start = i+1;
		int sign = 1, base = 0;

		if (str[start] == '-') sign = -1, ++start;

		while (start < str.length() && is_numeric(str[start])) {
			base = 10*base + str[start++]-'0';
		}

		if (start >= str.length() || str[start] != ']') return false;

		*res = sign*base;

		return true;
	}

	node_t ski_from_str(std::string str) {
		std::vector<node_t> st;
		node_t root = -1;

		size_t i = 0;

		while (i < str.length()) {
			if (str[i] == ' ') i++;
			else if (str[i] == '(') {
				i++;
				if (root != -1) st.push_back(root);
				root = -1;

			} else if (str[i] == ')') {
				i++;
				if (st.size()) {
					if (root == -1) return -1;
					node_t right = root;
					root = new_node(st.back(), right);
					st.pop_back();
				}

#define PARSE_COMBINATOR(sym) \
			} else if (str[i] == (#sym[0])) { \
				i++; \
				node_t next = new_node(sym); \
				if (root == -1) root = next; \
				else { \
					node_t left = root; \
					root = new_node(left, next); \
				}

			PARSE_COMBINATOR(S)
			PARSE_COMBINATOR(K)
			PARSE_COMBINATOR(I)

#undef PARSE_COMBINATOR

			} else if (str[i] == '[') {
				if (match(str, i, "[True]")) {
					i += 6;
					node_t next = new_node(true);
					if (root == -1) root = next;
					else {
						node_t left = root;
						root = new_node(left, next);
					}

				} else if (match(str, i, "[False]")) {
					i += 7;
					node_t next = new_node(false);
					if (root == -1) root = next;
					else {
						node_t left = root;
						root = new_node(left, next);
					}

				} else {
					int val;

					if (match_int(str, i, &val)) {
						while (str[i] != ']') i++;
						i++;
						node_t next = new_node(val);
						if (root == -1) root = next;
						else {
							node_t left = root;
							root = new_node(left, next);
						}

					} else {
						symbol_t sym = None;

						if (match(str, i, "[+]")) sym = Plus, i+=3;
						else if (match(str, i, "[-]")) sym = Minus, i+=3;
						else if (match(str, i, "[*]")) sym = Times, i+=3;
						else if (match(str, i, "[/]")) sym = Divide, i+=3;
						else if (match(str, i, "[%]")) sym = Mod, i+=3;
						else if (match(str, i, "[<]")) sym = Less, i+=3;
						else if (match(str, i, "[<=]")) sym = LessEq, i+=4;
						else if (match(str, i, "[==]")) sym = Equal, i+=4;
						else if (match(str, i, "[!=]")) sym = NotEq, i+=4;
						else if (match(str, i, "[>=]")) sym = Greater, i+=4;
						else if (match(str, i, "[>]")) sym = GreaterEq, i+=3;
						else { i++; continue; }

						node_t next = new_node(sym);
						if (root == -1) root = next;
						else {
							node_t left = root;
							root = new_node(left, next);
						}
					}
				}

			} else i++;
		}

		if (st.size()) return -1;

		return root;
	}
}

using namespace PARSE_SKI;

node_t reduce(node_t n) {
	if (n == -1) return -1;

	std::vector<node_t> stack;
	node_t p = n;

#define get node_cache[stack.back()].right; stack.pop_back()
#define join(z) \
	if (stack.size()) node_cache[stack.back()].left = z; p = z; done = false
#define P node_cache[p]

	while (true) {
		if (p == -1) break;
		while (P.s == None) stack.push_back(p), p = P.left;
		bool done = true;

		switch (P.s) {
			case S:
				if (stack.size() >= 3) {
					node_t x = get;
					node_t y = get;
					node_t z = get;

					node_t next = new_node(new_node(x, z), new_node(y, z));
					join(next);
				}
				break;

			case K:
				if (stack.size() >= 2) {
					node_t x = get;
					node_t y = get;

					join(x);
				}
				break;

			case I:
				if (stack.size() >= 1) {
					node_t x = get;
					join(x);
				}
				break;

#define OP(sym, oper) \
			case sym : \
				if (stack.size() >= 2) { \
					node_t x = node_cache[stack[stack.size()-1]].right; \
					node_t y = node_cache[stack[stack.size()-2]].right; \
					if (node_cache[x].s == None) x = reduce(x); \
					if (node_cache[y].s == None) y = reduce(y); \
					if (node_cache[x].s == Integer && \
						node_cache[y].s == Integer) { \
						stack.pop_back(); \
						stack.pop_back(); \
						node_t next = new_node(node_cache[x].val oper \
								node_cache[y].val); \
						join(next); \
					} \
				} \
				break;

			OP(Plus, +)
			OP(Minus, -)
			OP(Times, *)
			OP(Divide, /)
			OP(Mod, %)

			OP(Less, <)
			OP(LessEq, <=)
			OP(Equal, ==)
			OP(NotEq, !=)
			OP(GreaterEq, >=)
			OP(Greater, >)

#undef OP

			default:
				break;
		}

		if (done) break;
	}

#undef get
#undef join
#undef set

	return stack.size() ? stack[0] : p;
}
