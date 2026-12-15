#include <vector>
#include <string>

enum symbol_t {
	None,
	Unit,
	S,
	K,
	I,
	Y,
// arithmetic
	Integer,
	Plus,
	Minus,
	Times,
	Divide,
	Mod,
// comparison
	Less,
	LessEq,
	Equal,
	NotEq,
	GreaterEq,
	Greater,
// sequence monad
	Bind,
	Then,
// IO
	GetChar,
	PutChar,
	PeekChar,
// list monoid
	Nil,
	Cons,
	END,
};

struct node {
	node *left, *right;
	symbol_t s;
	int32_t val;
	bool reduced;
};

typedef node* node_t;
node_t nil = NULL;

std::vector<node*> block_map;
node *block = NULL;
size_t fill = 0;

#define balance_blocks \
	if (block == NULL || fill == 16384) { \
		block = new node[16384]; \
		block_map.push_back(block); \
		fill = 0; \
	}

node_t new_node(node_t left, node_t right) {
	if (left == NULL || right == NULL) return NULL;
	balance_blocks
	block[fill++] = { left, right, None, 0, false };
	return block+fill-1;
}

node_t new_node(symbol_t sym) {
	balance_blocks
	block[fill++] = { nil, nil, sym, 0, true };
	return block+fill-1;
}

node_t new_node(int32_t val) {
	balance_blocks
	block[fill++] = { nil, nil, Integer, val, true };
	return block+fill-1;
}

node_t new_node(bool val) {
	if (val) return new_node(K);
	else {
		node_t ret = new_node(new_node(K), new_node(I));
		ret->reduced = true;
		return ret;
	}
}

node_t clone(node_t n) {
	if (n->s == None) {
		node_t ret = new_node(clone(n->left), clone(n->right));
		ret->reduced = n->reduced;
		return ret;
	}

	balance_blocks
	std::memcpy(block+fill, n, sizeof(node));
	return block+(fill++);
}

node_t clone_nr(node_t n) {
	if (n->s == None) {
		node_t ret = new_node(clone_nr(n->left), clone_nr(n->right));
		ret->reduced = false;
		return ret;
	}

	balance_blocks
	std::memcpy(block+fill, n, sizeof(node));
	return block+(fill++);
}

#undef balance_blocks

void cleanup_nodes() {
	for (node *block : block_map) free(block);
	block_map.clear();
	block = NULL;
	fill = 0;
}

namespace PRINT_SKI {
	std::string print(symbol_t s) {
		if (s == S) return "S";
		else if (s == K) return "K";
		else if (s == I) return "I";
		else if (s == Y) return "Y";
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
		else if (s == Bind) return "[>>=]";
		else if (s == Then) return "[>>]";
		else if (s == Unit) return "()";
		else if (s == GetChar) return "getchar";
		else if (s == PutChar) return "putchar";
		else if (s == PeekChar) return "peekchar";
		else if (s == Nil) return "nil";
		else if (s == Cons) return "cons";
		else return "{??}";
	}

	std::string print_2(symbol_t s) {
		if (s == Unit) return "()";
		else if (s == GetChar) return "[getchar]";
		else if (s == PutChar) return "[putchar]";
		else if (s == PeekChar) return "[peekchar]";
		else if (s == Nil) return "[nil]";
		else if (s == Cons) return "[cons]";
		else return print(s);
	}

	std::string print(node_t n);

	std::string print_right(node_t n) {
		if (n == nil) return "()";
		if (n->s == None) return "(" + print(n) + ")";
		else return print(n);
	}

	std::string print(node_t n) {
		if (n == nil) return "()";
		if (n->s == None) return print(n->left) + print_right(n->right);
		else if (n->s == Integer) return "[" + std::to_string(n->val) + "]";
		else return print_2(n->s);
	}
};

using namespace PRINT_SKI;

namespace PARSE_SKI {
	bool is_whitespace(char c) {
		return c == ' ' || c == '\n';
	}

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
		node_t root = nil;

		size_t i = 0;

		while (i < str.length()) {
			if (str[i] == ' ') i++;
			else if (str[i] == '(') {
				i++;
				if (root != nil) st.push_back(root);
				root = nil;

			} else if (str[i] == ')') {
				i++;
				if (st.size()) {
					if (root == nil) root = new_node(Unit);
					node_t right = root;
					root = new_node(st.back(), right);
					st.pop_back();
				}

#define PARSE_COMBINATOR(sym) \
			} else if (str[i] == (#sym[0])) { \
				i++; \
				node_t next = new_node(sym); \
				if (root == nil) root = next; \
				else { \
					node_t left = root; \
					root = new_node(left, next); \
				}

			PARSE_COMBINATOR(S)
			PARSE_COMBINATOR(K)
			PARSE_COMBINATOR(I)
			PARSE_COMBINATOR(Y)

#undef PARSE_COMBINATOR

			} else if (str[i] == '[') {
				if (match(str, i, "[true]")) {
					i += 6;
					node_t next = new_node(true);
					if (root == nil) root = next;
					else {
						node_t left = root;
						root = new_node(left, next);
					}

				} else if (match(str, i, "[false]")) {
					i += 7;
					node_t next = new_node(false);
					if (root == nil) root = next;
					else {
						node_t left = root;
						root = new_node(left, next);
					}

				} else if (match(str, i, "[-]")) {
					i += 3;
					node_t next = new_node(Minus);
					if (root == nil) root = next;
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
						if (root == nil) root = next;
						else {
							node_t left = root;
							root = new_node(left, next);
						}

					} else {
						symbol_t sym = None;

						for (int j=0; j<static_cast<int>(END); j++) {
							std::string J = print_2(static_cast<symbol_t>(j));
							if (match(str, i, J)) {
								sym = static_cast<symbol_t>(j);
								i += J.length();
								break;
							}
						}

						if (sym == None) { i++; continue; }

						node_t next = new_node(sym);
						if (root == nil) root = next;
						else {
							node_t left = root;
							root = new_node(left, next);
						}
					}
				}

			} else i++;
		}

		if (st.size()) return nil;

		return root;
	}
}

using namespace PARSE_SKI;

node_t reduce(node_t n, bool IO) {
	if (n == nil) return n;

	if (n->s == GetChar) {
		if (IO) {
			char c;
			if (!std::cin.get(c)) c = '\n';
			n->s = Integer;
			n->val = c;
			n->reduced = true;
			return n;
		} else {
			n->reduced = true;
			return n;
		}
	}

	if (n->s == PeekChar) {
		if (IO) {
			int c = std::cin.peek();
			if (c == EOF) c = '\n';
			n->s = Integer;
			n->val = c;
			n->reduced = true;
			return n;
		} else {
			n->reduced = true;
			return n;
		}
	}

	if (n->reduced) return n;

	reduce(n->left, IO);

	if (n->left->s == I) {
		std::memcpy(n, reduce(n->right, IO), sizeof(node));
		return n;
	}

	if (n->left->s == Y) {
		std::memcpy(n, reduce(new_node(n->right,
			new_node(new_node(Y), n->right)), IO), sizeof(node));
		return n;
	}

	if (n->left->s == PutChar) {
		reduce(n->right, IO);
		if (n->right->s == Integer) {
			if (IO) {
				std::cout << (char) n->right->val;
				n->s = Unit;
				n->reduced = true;
				return n;
			} else {
				n->reduced = true;
				return n;
			}
		}
	}

	if (n->left->s == None) {
		if (n->left->left->s == K) {
			std::memcpy(n, reduce(n->left->right, IO), sizeof(node));
			return n;
		}

		if (n->left->left->s == Nil) {
			std::memcpy(n, reduce(n->right, IO), sizeof(node));
			return n;
		}

		if (n->left->left->s == Bind) {
			node_t a = reduce(n->left->right, false);
			if (IO) {
				a = reduce(clone_nr(a), true);
				node_t ab = n->right;
				std::memcpy(n, reduce(new_node(ab, a), IO), sizeof(node));
				return n;
			} else {
				n->reduced = true;
				return n;
			}
		}

		if (n->left->left->s == Then) {
			node_t a = reduce(n->left->right, false);
			if (IO) {
				a = reduce(clone_nr(a), true);
				std::memcpy(n, reduce(n->right, IO), sizeof(node));
				return n;
			} else {
				n->reduced = true;
				return n;
			}
		}

		if (n->left->left->s == None) {
			if (n->left->left->left->s == S) {
				node_t x = n->left->left->right;
				node_t y = n->left->right;
				node_t z = n->right;

				std::memcpy(n, reduce(new_node(
					x->s == None && x->left->s == K ? x->right :
						(x->s == I ? z : new_node(x, z)),
					y->s == None && y->left->s == K ? y->right :
						(y->s == I ? z : new_node(y, z))
				), IO), sizeof(node));

				return n;
			}

			if (n->left->left->left->s == None) {
				if (n->left->left->left->left->s == Cons) {
					node_t x = n->left->left->left->right;
					node_t xs = n->left->left->right;
					node_t f = n->left->right;
					node_t r = n->right;

					std::memcpy(n, reduce(new_node(
						new_node(new_node(f, x), xs), new_node(new_node(xs, f), r)
					), IO), sizeof(node));

					return n;
				}
			}
		}

#define OP(sym, oper) \
		if (n->left->left->s == sym) { \
			reduce(n->left->right, IO); \
			reduce(n->right, IO); \
			if (n->left->right->s == Integer && n->right->s == Integer) { \
				std::memcpy(n, \
					new_node(n->left->right->val oper n->right->val), \
					sizeof(node)); \
				return n; \
			} \
		}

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

	}

	n->reduced = true;
	return n;
}
