#include <vector>
#include <string>
#include <map>

enum lambda_term_type {
	Var,
	Int,
	Comb,
	Function,
	Application,
};

std::vector<std::string> string_comp_1;
std::map<std::string, size_t> string_comp_2;
typedef size_t string_index_t;

string_index_t index_of(std::string str) {
	if (string_comp_2.find(str) == string_comp_2.end()) {
		string_comp_2[str] = string_comp_1.size();
		string_comp_1.push_back(str);
	}

	return string_comp_2[str];
}

std::string at_index(string_index_t i) {
	return string_comp_1[i];
}

struct lambda_term_data {
	string_index_t Var;
	int Int;
	symbol_t Comb;
};

struct term {
	lambda_term_type t;
	term *left, *right;
	lambda_term_data d;

	term(std::string str) {
		t = Var;
		left = NULL;
		right = NULL;
		d.Var = index_of(str);
	}

	term(string_index_t str) {
		t = Var;
		left = NULL;
		right = NULL;
		d.Var = str;
	}

	term(int i) {
		t = Int;
		left = NULL;
		right = NULL;
		d.Int = i;
	}

	term(symbol_t s) {
		t = Comb;
		left = NULL;
		right = NULL;
		d.Comb = s;
	}

	term(std::string arg, term *body) {
		t = Function;
		left = new term(arg);
		right = body;
	}

	term(string_index_t arg, term *body) {
		t = Function;
		left = new term(arg);
		right = body;
	}

	term(term *a, term *b) {
		t = Application;
		left = a;
		right = b;
	}
};

typedef term* term_t;

std::string print(term_t n);

std::string print_right(term_t n) {
	if (n->t == Application) return "(" + print(n) + ")";
	else return print(n);
}

std::string print(term_t n) {
	if (n == NULL) return "()";
	else if (n->t == Function)
		return "(L" + print(n->left) + "." + print(n->right) + ")";
	else if (n->t == Var) return at_index(n->d.Var);
	else if (n->t == Int) return std::to_string(n->d.Int);
	else if (n->t == Comb) return print(n->d.Comb);
	else if (n->t == Application)
		return print(n->left) + " " + print_right(n->right);
	else return "{??}";
}

term_t clone(term_t n) {
	if (n == NULL) return NULL;
	if (n->t == Var) return new term(n->d.Var);
	if (n->t == Int) return new term(n->d.Int);
	if (n->t == Comb) return new term(n->d.Comb);
	if (n->t == Application) {
		term_t l = clone(n->left);
		term_t r = clone(n->right);
		if (l == NULL || r == NULL) return NULL;
		return new term(l, r);
	}
	if (n->t == Function) {
		if (n->left == NULL || n->left->t != Var) return NULL;
		string_index_t idx = n->left->d.Var;
		term_t r = clone(n->right);
		if (r == NULL) return NULL;
		return new term(at_index(idx), r);
	}
	return NULL;
}

void cleanup(term_t n) {
	if (n == NULL) return;
	if (n->t == Var || n->t == Int || n->t == Comb) free(n);
	else cleanup(n->left), cleanup(n->right), free(n);
}

enum lambda_parse_node_t {
	StrNode,
	IntNode,
	ArgNode,
	ParenNode,
};

struct lambda_parse_node_data {
	std::string Str;
	std::string Arg;
	int Int;
};

struct lambda_parse_node {
	std::vector<lambda_parse_node*> nodes;
	lambda_parse_node_t type;
	lambda_parse_node_data content;

	lambda_parse_node() {
		type = ParenNode;
	}

	lambda_parse_node(std::string str) {
		content.Str = str;
		type = StrNode;
	}

	lambda_parse_node(std::string str, int x) {
		content.Arg = str;
		type = ArgNode;
	}

	lambda_parse_node(int i) {
		content.Int = i;
		type = IntNode;
	}

	void add_node(lambda_parse_node *node) {
		nodes.push_back(node);
	}
};

void cleanup(lambda_parse_node *n) {
	if (n == NULL) return;
	for (lambda_parse_node *m : n->nodes) cleanup(m);
	free(n);
}

term_t parse(lambda_parse_node *n) {
	if (n->type == ParenNode) {
		term_t root = NULL;

		if (n->nodes.size() == 0) return NULL;
		if (n->nodes[0]->type == ArgNode) {
			if (n->nodes.size() == 1) return NULL;
			std::string name = n->nodes[0]->content.Arg;
			n->nodes.erase(n->nodes.begin());
			if (n->nodes[0]->type == ArgNode) return NULL;
			term_t res = parse(n);
			if (res == NULL) return NULL;
			return new term(name, res);
		}

		for (lambda_parse_node *m : n->nodes) {
			if (m->type != StrNode && m->type != IntNode &&
					m->type != ParenNode) return NULL;
			term_t res = parse(m);
			if (res == NULL) return NULL;
			if (root == NULL) root = res;
			else root = new term(root, res);
		}

		return root;

	} else if (n->type == StrNode) {
		for (int i=0; i<static_cast<int>(END); i++) {
			symbol_t I = static_cast<symbol_t>(i);
			if (n->content.Str == print(I)) {
				return new term(I);
			}
		}

		return new term(n->content.Str);

	} else if (n->type == IntNode) {
		return new term(n->content.Int);

	} else return NULL;
}

term_t lambda_from_str(std::string Str) {
	std::vector<lambda_parse_node*> st;
	lambda_parse_node *root = new lambda_parse_node();
	std::string str = Str + ' ';

	size_t i=0;
	while (i < str.length()) {
		char c = str[i];

		if (c == '(') {
			st.push_back(root);
			root = new lambda_parse_node();
			i++;

		} else if (c == ')') {
			if (st.size() == 0) return NULL;
			if (root->nodes.size() == 0) return NULL;
			lambda_parse_node *old = root;
			root = st.back();
			st.pop_back();
			root->add_node(old);
			i++;

		} else if (c == 'L') {
			size_t j = i+2;
			if (i+1 >= str.length() || !is_alpha(str[i+1])) return NULL;
			while (j < str.length() && is_alphanumeric(str[j])) j++;
			if (j >= str.length() || str[j] != '.') return NULL;
			root->add_node(new lambda_parse_node(str.substr(i+1, j-i-1), 0));
			i = j+1;

		} else if (c == '-' && i+1 < str.length() && is_numeric(str[i+1])) {
			size_t j = i+1;
			int base = 0;
			while (j < str.length() && is_numeric(str[j]))
				base = 10*base + str[j]-'0', j++;
			if (j >= str.length() ||
					(str[j] != ' ' && str[j] != ')' && str[j] != '('))
				return NULL;
			root->add_node(new lambda_parse_node(-base));
			i = j;

		} else if (is_numeric(c)) {
			size_t j = i;
			int base = 0;
			while (j < str.length() && is_numeric(str[j]))
				base = 10*base + str[j]-'0', j++;
			if (j >= str.length() ||
					(str[j] != ' ' && str[j] != ')' && str[j] != '('))
				return NULL;
			root->add_node(new lambda_parse_node(base));
			i = j;

		} else {
			bool is_combinator = false;

			for (int j=0; j<static_cast<int>(END); j++) {
				std::string J = print(static_cast<symbol_t>(j));
				if (match_2(str, i, J)) {
					root->add_node(new lambda_parse_node(J));
					i += J.length();
					is_combinator = true;
					break;
				}
			}

			if (!is_combinator) {
				if (is_alpha(c)) {
					size_t j = i+1;
					while (j < str.length() && is_alphanumeric(str[j])) j++;
					if (j >= str.length() ||
							(str[j] != ' ' && str[j] != ')' && str[j] != '('))
						return NULL;
					root->add_node(new lambda_parse_node(str.substr(i, j-i)));
					i = j;

				} else i++;
			}
		}
	}

	if (st.size()) return NULL;

	term_t res = parse(root);
	cleanup(root);
	return res;
}

bool uses_var(term_t t, string_index_t var) {
	if (t == NULL) return false;
	if (t->t == Int) return false;
	if (t->t == Comb) return false;
	if (t->t == Var) return t->d.Var == var;
	if (t->t == Function) return uses_var(t->right, var);
	if (t->t == Application)
		return uses_var(t->left, var) || uses_var(t->right, var);
	return false;
}

term_t inner_reduce(term_t t) {
	if (t->t == Function) {
		if (t->left == NULL || t->left->t != Var) return NULL;
		string_index_t arg = t->left->d.Var;
		if (t->right == NULL) return NULL;

		if (t->right->t == Function) {
			term_t body = inner_reduce(t->right);
			term_t head = new term(arg, body);
			term_t res = inner_reduce(head);
			cleanup(head);
			return res;
			
		} else if (t->right->t == Application) {
			term_t T = t->right;
			if (T->right->t == Var && T->right->d.Var == arg &&
					!uses_var(T->left, arg)) {
				return inner_reduce(T->left);

			} else {
				term_t l = NULL, r = NULL;

				if (uses_var(T->left, arg)) {
					term_t head = new term(arg, clone(T->left));
					l = inner_reduce(head);
					cleanup(head);

				} else l = new term(new term(K), inner_reduce(T->left));

				if (uses_var(T->right, arg)) {
					term_t head = new term(arg, clone(T->right));
					r = inner_reduce(head);
					cleanup(head);

				} else r = new term(new term(K), inner_reduce(T->right));

				if (l == NULL || r == NULL) return NULL;
				return new term(new term(new term(S), l), r);
			}

		} else if (t->right->t == Var) {
			if (t->right->d.Var == arg) return new term(I);
			else return new term(new term(K), new term(t->right->d.Var));

		} else if (t->right->t == Int) {
			return new term(new term(K), new term(t->right->d.Int));

		} else if (t->right->t == Comb) {
			return new term(new term(K), new term(t->right->d.Comb));

		} else return NULL;

	} else if(t->t == Application) {
		term_t l = inner_reduce(t->left);
		term_t r = inner_reduce(t->right);
		if (l == NULL || r == NULL) return NULL;
		return new term(l, r);

	} else if (t->t == Int) return new term(t->d.Int);
	else if (t->t == Comb) return new term(t->d.Comb);
	else if (t->t == Var) return new term(t->d.Var);
	return NULL;
}

node_t outer_reduce(term_t t) {
	if (t == NULL) return nil;
	else if (t->t == Application) {
		node_t l = outer_reduce(t->left);
		node_t r = outer_reduce(t->right);
		if (l == nil || r == nil) return nil;
		return new_node(l, r);

	} else if (t->t == Comb) return new_node(t->d.Comb);
	else if (t->t == Int) return new_node(t->d.Int);
	else return nil;
}

node_t reduce(term_t t) {
	if (t == NULL) return nil;
	term_t T = inner_reduce(t);
	node_t res = outer_reduce(T);
	cleanup(T);
	return res;
}
