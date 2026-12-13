#include <string_view>
#include <vector>
#include <string>
#include <span>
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
	bool reduced;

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

	term(bool b) {
		if (b) {
			t = Comb;
			left = NULL;
			right = NULL;
			d.Comb = K;
		} else {
			t = Application;
			left = new term(K);
			right = new term(I);
		}
	}

	term(std::string_view s) {
		static term *SKS = new term(new term(S),
			new term(new term(K), new term(S)));
		static term *SKK = new term(new term(S),
			new term(new term(K), new term(K)));
		static term *SKSKS = new term(new term(S),
			new term(new term(K), SKS));
		static term *SKSKSKS = new term(new term(S),
			new term(new term(K), SKSKS));
		static term *SKSKK = new term(new term(S),
			new term(new term(K), SKK));
		static term *SKSIK = new term(new term(
			new term(S), new term(new term(K),
				new term(new term(S), new term(I)))),
			new term(K));
		static term *KSKKK = new term(new term(K),
			new term(SKK, new term(K)));
		static term *cons = new term(new term(
				new term(S),
				new term(SKS,
				new term(SKSKS,
				new term(SKSKSKS,
				new term(SKS,
				new term(SKSKS,
				new term(SKSKK, SKSIK))))))
			), KSKKK);

		if (s.length() == 0) {
			t = Application;
			left = new term(K);
			right = new term(I);
		} else {
			t = Application;
			left = new term(cons, new term((int) s[0]));
			right = new term(s.substr(1));
		}
	}
};

typedef term* term_t;

std::string print(term_t n);

std::string print(term_t n) {
	if (n == NULL) return "()";
	if (n->t == Application) {
		std::string ret;
		if (n->left->t == Function) ret += "(";
		ret += print(n->left);
		if (n->left->t == Function) ret += ")";
		if (n->right->t != Function && n->right->t != Application) ret += " ";
		if (n->right->t == Function || n->right->t == Application) ret += "(";
		ret += print(n->right);
		if (n->right->t == Function || n->right->t == Application) ret += ")";
		return ret;
	}

	else if (n->t == Function) return print(n->left) + "." + print(n->right);
	else if (n->t == Var) return at_index(n->d.Var);
	else if (n->t == Int) return std::to_string(n->d.Int);
	else if (n->t == Comb) return print(n->d.Comb);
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
		return new term(idx, r);
	}
	return NULL;
}

void cleanup(term_t n) {
	if (n == NULL) return;
	if (n->t == Var || n->t == Int || n->t == Comb) free(n);
	else cleanup(n->left), cleanup(n->right), free(n);
}

enum lambda_token_t {
	NoneTok,
	LeftTok,
	RightTok,
	CombTok,
	InfixCombTok,
	CharTok,
	BoolTok,
	IntTok,
	NegIntTok,
	StrTok,
	VarTok,
	InfixVarTok,
	ArgTok,
};

struct lambda_token {
	lambda_token_t t;
	std::string str;
	string_index_t Str;
	symbol_t Comb;
	bool Bool;
	int Int;
};

lambda_token copy(lambda_token tok) {
	lambda_token res;
	res.t = tok.t;
	res.Str = tok.Str;
	res.Comb = tok.Comb;
	res.Bool = tok.Bool;
	res.Int = tok.Int;
	return res;
}

std::vector<lambda_token> lambda_tokenize_str(std::string Str) {
	std::vector<lambda_token> tokens;
	std::vector<lambda_token> empty;
	std::string str = Str + ' ';

	lambda_token token;
	token.t = NoneTok;
	token.str = "";

	for (char c : str) {
		switch (token.t) {
			case LeftTok:
				return empty; // should be unreachable

			case RightTok:
				return empty; // should be unreachable

			case VarTok:
				return empty; // should be unreachable

			case InfixVarTok:
				return empty; // should be unreachable

			case InfixCombTok:
				return empty; // should be unreachable

			case BoolTok:
				return empty; // should be unreachable

			case NoneTok:
				if (is_whitespace(c)) break;
				else if (c == '(') {
					token.t = LeftTok;
					tokens.push_back(copy(token));
					token.t = NoneTok;
					break;
				} else if (c == ')') {
					token.t = RightTok;
					tokens.push_back(copy(token));
					token.t = NoneTok;
					break;
				} else if (c == '[') {
					token.t = CombTok;
					token.str = "[";
					break;
				} else if (c == '-') {
					token.t = NegIntTok;
					token.Int = -1;
					break;
				} else if (is_numeric(c)) {
					token.t = IntTok;
					token.Int = c-'0';
					break;
				} else if (is_alpha(c)) {
					token.t = StrTok;
					token.str = std::string(1, c);
					break;
				} else if (c == '\\') {
					token.t = ArgTok;
					break;
				} else if (c == '\'') {
					token.t = CharTok;
					token.Int = -1;
					break;
				} else if (c == '"') {
					token.t = StrTok;
					token.str = std::string(1, c);
					break;
				} else if (c == ',') {
					token.t = StrTok;
					token.str = std::string(1, c);
					break;
				} else {
					bool found = false;
					for (int j=0; !found && j<static_cast<int>(END); j++) {
						std::string J = print(static_cast<symbol_t>(j));
						if (c == J[1]) found = true;
					}
					if (!found) return empty;
					token.t = StrTok;
					token.str = std::string(1, c);
					break;
				}

			case CharTok:
				if (token.Int == -1) {
					if (c == '\\') {
						token.Int = -2;
						break;
					}
					token.Int = c;
					break;
				} else if (c == '\'') {
					if (token.Int == -2) token.Int = '\\';
					token.t = IntTok;
					tokens.push_back(copy(token));
					token.t = NoneTok;
					break;
				} else if (token.Int == -2 && c == 'n') {
					token.Int = '\n';
					break;
				} else return empty; // unfinished char expr

			case CombTok:
				if (is_whitespace(c)) return empty; // missing ] in combinator
				else if (c == ']') {
					token.str += ']';
					token.Comb = None;
					for (int j=0; j<static_cast<int>(END); j++) {
						std::string J = print(static_cast<symbol_t>(j));
						if (token.str == J)
							token.Comb = static_cast<symbol_t>(j);
					}
					if (token.Comb == None) return empty; // invalid combinator
					tokens.push_back(copy(token));
					token.t = NoneTok;
					token.str = "";
					break;
				} else {
					token.str += c;
					break;
				}

			case IntTok:
				if (is_numeric(c)) {
					token.Int = token.Int*10 + c-'0';
					break;
				} else if (c == '(') {
					tokens.push_back(copy(token));
					token.t = LeftTok;
					tokens.push_back(copy(token));
					token.t = NoneTok;
					break;
				} else if (c == ')') {
					tokens.push_back(copy(token));
					token.t = RightTok;
					tokens.push_back(copy(token));
					token.t = NoneTok;
					break;
				} else if (is_whitespace(c)) {
					tokens.push_back(copy(token));
					token.t = NoneTok;
					break;
				} else return empty; // invalid character in integer token

			case NegIntTok:
				if (is_numeric(c)) {
					if (token.Int == -1) token.Int = 0;
					token.Int = token.Int*10 + c-'0';
					break;
				} else if (c == '(' || c == ')' || is_whitespace(c)) {
					if (token.Int == -1) {
						token.t = InfixCombTok;
						token.Comb = Minus;
						tokens.push_back(copy(token));
						if (c == '(') {
							token.t = LeftTok;
							tokens.push_back(copy(token));
						} else if (c == ')') {
							token.t = RightTok;
							tokens.push_back(copy(token));
						}
						token.t = NoneTok;
						break;
					}
					token.Int *= -1;
					token.t = IntTok;
					tokens.push_back(copy(token));
					if (c == '(') {
						token.t = LeftTok;
						tokens.push_back(copy(token));
					} else if (c == ')') {
						token.t = RightTok;
						tokens.push_back(copy(token));
					}
					token.t = NoneTok;
					break;
				} else return empty; // invalid character in integer token

			case StrTok:
				if (c == '.') {
					token.t = ArgTok;
					if (token.str == "S") return empty;
						// invalid lambda argument name (SKI)
					if (token.str == "K") return empty;
						// invalid lambda argument name (SKI)
					if (token.str == "I") return empty;
						// invalid lambda argument name (SKI)
					if (token.str == "true") return empty;
						// invalid lambda argument name (SKI)
					if (token.str == "false") return empty;
						// invalid lambda argument name (SKI)
					if (token.str.length() == 0 || !is_alpha(token.str[0]))
						return empty;
					for (int i=1; i<token.str.length(); i++)
						if (!is_alphanumeric(token.str[i])) return empty;
					token.Str = index_of(token.str);
					token.str = "";
					tokens.push_back(copy(token));
					token.t = NoneTok;
					break;
				} else if (token.str[0] == '"') {
					if (c == '"') {
						token.Str = index_of(token.str.substr(1));
						token.str = "";
						tokens.push_back(copy(token));
						token.t = NoneTok;
						break;
					} else {
						token.str += c;
						break;
					}
				} else if (c == '(' || c == ')' || is_whitespace(c)) {
					token.t = VarTok;
					if (token.str == "S")
						token.str = "", token.t = CombTok, token.Comb = S;
					if (token.str == "K")
						token.str = "", token.t = CombTok, token.Comb = K;
					if (token.str == "I")
						token.str = "", token.t = CombTok, token.Comb = I;
					if (token.str == "true")
						token.str = "", token.t = BoolTok, token.Bool = true;
					if (token.str == "false")
						token.str = "", token.t = BoolTok, token.Bool = false;
					if (token.t != VarTok) {
						token.str = "";
						tokens.push_back(copy(token));
						if (c == '(') {
							token.t = LeftTok;
							tokens.push_back(copy(token));
						} else if (c == ')') {
							token.t = RightTok;
							tokens.push_back(copy(token));
						}
						token.t = NoneTok;
						break;
					}
					if (token.str.length() == 0) return empty;
					if (token.str[0] == ',') token.t = InfixVarTok,
						token.str = token.str.substr(1);
					if (token.str.length() == 0) return empty;
					std::string _str = "[" + token.str + "]";
					token.Comb = None;
					for (int j=0; j<static_cast<int>(END); j++) {
						std::string J = print(static_cast<symbol_t>(j));
						if (_str == J) token.Comb = static_cast<symbol_t>(j);
					}
					if (token.Comb != None) {
						token.t = InfixCombTok;
						token.str = "";
						tokens.push_back(copy(token));
						if (c == '(') {
							token.t = LeftTok;
							tokens.push_back(copy(token));
						} else if (c == ')') {
							token.t = RightTok;
							tokens.push_back(copy(token));
						}
						token.t = NoneTok;
						break;
					}
					for (int i=1; i<token.str.length(); i++)
						if (!is_alphanumeric(token.str[i])) return empty;
					token.Str = index_of(token.str);
					token.str = "";
					tokens.push_back(copy(token));
					if (c == '(') {
						token.t = LeftTok;
						tokens.push_back(copy(token));
					} else if (c == ')') {
						token.t = RightTok;
						tokens.push_back(copy(token));
					}
					token.t = NoneTok;
					break;
				} else {
					token.str += c;
					break;
				}

			case ArgTok: 
				if (is_alpha(c) && token.str.length() == 0) {
					token.t = StrTok;
					token.str = std::string(1, c);
					break;
				} else return empty; // invalid starting token for argument
		}
	}

	return tokens;
}

struct lambda_parse_res {
	bool parsed, infix;
	term_t res;
	std::span<lambda_token> rem;
};

lambda_parse_res parse_lambda_terms(std::span<lambda_token> tokens);

lambda_parse_res parse_lambda_term(std::span<lambda_token> tokens) {
	if (tokens.size() == 0) return { false, false, NULL, tokens };
	
	if (tokens[0].t == LeftTok) {
		size_t idx = 1, depth = 1;
		while (idx < tokens.size() && depth > 0) {
			if (tokens[idx].t == LeftTok) depth++;
			if (tokens[idx].t == RightTok) depth--;
			if (depth > 0) idx++;
		}

		if (idx < tokens.size() && depth == 0) {
			lambda_parse_res inner_terms =
				parse_lambda_terms(tokens.subspan(1, idx-1));
			if (!inner_terms.parsed) return { false, false, NULL, tokens };
			else if (inner_terms.res == NULL)
				return { false, false, NULL, tokens };
			return { true, false, inner_terms.res, tokens.subspan(idx+1) };
		} else return { false, false, NULL, tokens };
	}

	if (tokens[0].t == ArgTok) {
		lambda_parse_res body_terms = parse_lambda_terms(tokens.subspan(1));
		if (!body_terms.parsed) return { false, false, NULL, tokens };
		return { true, false,
			new term(tokens[0].Str, body_terms.res), body_terms.rem };
	}

	if (tokens[0].t == VarTok)
		return { true, false, new term(tokens[0].Str), tokens.subspan(1) };

	if (tokens[0].t == InfixVarTok)
		return { true, true, new term(tokens[0].Str), tokens.subspan(1) };

	if (tokens[0].t == IntTok)
		return { true, false, new term(tokens[0].Int), tokens.subspan(1) };

	if (tokens[0].t == CombTok)
		return { true, false, new term(tokens[0].Comb), tokens.subspan(1) };

	if (tokens[0].t == BoolTok)
		return { true, false, new term(tokens[0].Bool), tokens.subspan(1) };

	if (tokens[0].t == InfixCombTok)
		return { true, true, new term(tokens[0].Comb), tokens.subspan(1) };

	if (tokens[0].t == StrTok){
		std::string _str = at_index(tokens[0].Str);
		std::string str = "";

		for (int i=0; i<_str.length(); i++) {
			if (_str[i] == '\\' && i+1 < _str.length()
					&& _str[i+1] == 'n') {
				str += '\n';
				i++;
				continue;
			}
			str += _str[i];
		}

		std::string_view str_v = std::string_view(str);
		return { true, false, new term(str_v), tokens.subspan(1) };
	}

	return { false, false, NULL, tokens };
}

lambda_parse_res parse_lambda_terms(std::span<lambda_token> tokens) {
	term_t res = NULL;

	while (tokens.size() > 0) {
		lambda_parse_res next_term = parse_lambda_term(tokens);
		if (!next_term.parsed) return { false, false, NULL, tokens };
		if (next_term.res == NULL) return { false, false, NULL, tokens };
		if (res == NULL) res = next_term.res;
		else if (next_term.infix) res = new term(next_term.res, res);
		else res = new term(res, next_term.res);

		tokens = next_term.rem;
	}

	return { true, false, res, tokens };
}

term_t lambda_from_str(std::string str) {
	std::vector<lambda_token> tokens = lambda_tokenize_str(str);
	lambda_parse_res parsed = parse_lambda_terms(std::span(tokens));
	return parsed.parsed ? parsed.res : NULL;
}

// deprecated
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

std::pair<bool, term_t> factor_arg(string_index_t arg, term_t t) {
	if (t->t == Application) {
		auto l = factor_arg(arg, t->left);
		auto r = factor_arg(arg, t->right);

		if (!l.first && !r.first) return { false, NULL };

		if (t->right->t == Var && t->right->d.Var == arg && !l.first)
			return { true, t->left };

		return {
			true,
			new term(new term(new term(S),
					l.first ? l.second : new term(new term(K), t->left)
				),
				r.second ? r.second : new term(new term(K), t->right)
			)
		};

	} else if (t->t == Var) {
		if (t->d.Var == arg) return { true, new term(I) };
		return { false, NULL };

	} else if (t->t == Int) return { false, NULL };
	else if (t->t == Comb) return { false, NULL };
	else return { false, NULL };
}

term_t inner_reduce(term_t t) {
	if (t->t == Function) {
		if (t->left == NULL || t->left->t != Var) return NULL;
		string_index_t arg = t->left->d.Var;
		if (t->right == NULL) return NULL;

		if (t->right->t == Function) {
			term_t body = inner_reduce(t->right);
			auto res = factor_arg(arg, body);
			return res.first ? res.second : new term(new term(K), body);
			
		} else if (t->right->t == Application) {
			term_t left = inner_reduce(t->right->left);
			term_t right = inner_reduce(t->right->right);

			auto l = factor_arg(arg, left);
			auto r = factor_arg(arg, right);

			if (!l.first && !r.first)
				return new term(new term(K), new term(left, right));

			if (t->right->right->t == Var && t->right->right->d.Var == arg
				&& !l.first) return left;

			return new term(new term(new term(S),
					l.first ? l.second : new term(new term(K), left)
				),
				r.first ? r.second : new term(new term(K), right)
			);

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
