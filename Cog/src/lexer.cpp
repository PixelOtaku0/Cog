#include <lexer.hpp>
#include <utils.hpp>

namespace cg {

	// Keywords
	const std::array<str, KeywordCount> KEYWORDS = {
		"if",
		"elif",
		"else",

		"while",
		"pass",

		"for",

		"fn",
		"return",

		"or",
		"and"
	};

	// Position
	Position::Position(i32 s, i32 e, i32 c, i32 l)
		: start(s), end(e), col(c), line(l) {
	}

	void Position::advance(char c) {

		end += 1;
		col += 1;

		// if we get to a new line, increment line count and reset column count.
		if (c == '\n') {
			line += 1;
			col = 0;
		}
	}

	Position Position::copy() {
		return Position(start, end, col, line);
	}


	// Token
	Token::Token(str val, Position pos, Type typ)
		: value(val), positiion(pos), type(typ) {
	}

	bool Token::matches(Type t, str v) const {
		return (type == t) && (value == v);
	}

	str Token::TypeToStr(Type t) {

		switch (t) {
			//case Token::Type::NIL: return "NIL"; break;
		case Token::Type::INT: return "INT"; break;
		case Token::Type::FLOAT: return "FLOAT"; break;
		case Token::Type::STRING: return "STRING"; break;
		case Token::Type::KEYWORD: return "KEYWORD"; break;
		case Token::Type::IDENTIFIER: return "IDENTIFIER"; break;

		case Token::Type::LPARENTH: return "LPARENTH"; break;
		case Token::Type::RPARENTH: return "RPARENTH"; break;
		case Token::Type::LSQUARE: return "LSQUARE"; break;
		case Token::Type::RSQUARE: return "RSQUARE"; break;
		case Token::Type::LCURL: return "LCURL"; break;
		case Token::Type::RCURL: return "RCURL"; break;

		case Token::Type::PLUS: return "PLUS"; break;
		case Token::Type::MINUS: return "MINUS"; break;
		case Token::Type::MUL: return "MUL"; break;
		case Token::Type::DIV: return "DIV"; break;
		case Token::Type::POW: return "POW"; break;
		case Token::Type::MOD: return "MOD"; break;

		case Token::Type::EQ: return "EQ"; break;
		case Token::Type::EE: return "EE"; break;
		case Token::Type::NE: return "NE"; break;
		case Token::Type::GT: return "GT"; break;
		case Token::Type::LT: return "LT"; break;
		case Token::Type::GTE: return "GTE"; break;
		case Token::Type::LTE: return "LTE"; break;
		case Token::Type::BANG: return "BANG"; break;

		case Token::Type::BIT_AND: return "BIT_AND"; break;
		case Token::Type::BIT_OR: return "BIT_OR"; break;
		case Token::Type::BIT_XOR: return "BIT_XOR"; break;
		case Token::Type::BIT_NOT: return "BIT_NOT"; break;
		case Token::Type::BIT_LSHFT: return "BIT_LSHFT"; break;
		case Token::Type::BIT_RSHFT: return "BIT_RSHFT"; break;

		case Token::Type::COMMA: return "COMMA"; break;
		case Token::Type::ARROW: return "ARROW"; break;
		case Token::Type::COLON: return "COLON"; break;
		case Token::Type::SEMICOLON: return "SEMICOLON"; break;
		case Token::Type::DOT: return "DOT"; break;
		case Token::Type::DOTDOT: return "DOTDOT"; break;

		case Token::Type::EoF: return "[EoF]"; break;

		default: ASSERT(0, "Invalid Token Type!");
		}

		// will never execute, this is only here to stop 'pedantic' warnings.
		return "";
	}



	// Lexer
	Lexer::Lexer(str fileName, str inputText) : m_fileName(fileName), m_inputText(inputText) {

		// check whether or not there's anything in the inputText to tokenize.
		ASSERT((!m_inputText.empty()), "cannot tokenize empty string");

		m_current_char = m_inputText[0];
		m_pos = { 0, 0, 0, 1 };
	}

	LexerResult Lexer::genTokens() {
		LexerResult result = {};

		while (m_pos.end < m_inputText.length()) {

			// skip white space
			if (contains(m_current_char, { ' ', '\n', '\t' })) advance();

			// skip comments
			else if (m_current_char == '#') {
				while (m_current_char != '\n' && m_current_char != '\n') advance();
				if (m_current_char != '\n') advance();
			}

			// single character lexemes
			else if (m_current_char == '(') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("(", m_pos.copy(), Token::Type::LPARENTH);
				advance();
			}
			else if (m_current_char == ')') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back(")", m_pos.copy(), Token::Type::RPARENTH);
				advance();
			}
			else if (m_current_char == '[') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("[", m_pos.copy(), Token::Type::LSQUARE);
				advance();
			}
			else if (m_current_char == ']') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("]", m_pos.copy(), Token::Type::RSQUARE);
				advance();
			}
			else if (m_current_char == '{') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("[", m_pos.copy(), Token::Type::LCURL);
				advance();
			}
			else if (m_current_char == '}') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("[", m_pos.copy(), Token::Type::RCURL);
				advance();
			}

			else if (m_current_char == '+') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("+", m_pos.copy(), Token::Type::PLUS);
				advance();
			}
			else if (m_current_char == '/') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("/", m_pos.copy(), Token::Type::DIV);
				advance();
			}
			else if (m_current_char == '%') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("%", m_pos.copy(), Token::Type::MOD);
				advance();
			}

			else if (m_current_char == '&') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("&", m_pos.copy(), Token::Type::BIT_AND);
				advance();
			}
			else if (m_current_char == '|') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("|", m_pos.copy(), Token::Type::BIT_OR);
				advance();
			}
			else if (m_current_char == '^') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("^", m_pos.copy(), Token::Type::BIT_XOR);
				advance();
			}
			else if (m_current_char == '~') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back("~", m_pos.copy(), Token::Type::BIT_NOT);
				advance();
			}

			else if (m_current_char == ',') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back(",", m_pos.copy(), Token::Type::COMMA);
				advance();
			}
			else if (m_current_char == ':') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back(":", m_pos.copy(), Token::Type::COLON);
				advance();
			}
			else if (m_current_char == ';') {
				m_pos.start = m_pos.end;
				result.tokenArray.emplace_back(";", m_pos.copy(), Token::Type::SEMICOLON);
				advance();
			}

			// two character lexemes
			else if (m_current_char == '=') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeEQ());
			}
			else if (m_current_char == '!') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeBANG());
			}
			else if (m_current_char == '>') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeGT());
			}
			else if (m_current_char == '<') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeLT());
			}
			else if (m_current_char == '.') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeDOT());
			}
			else if (m_current_char == '-') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeMINUS());
			}
			else if (m_current_char == '*') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeMUL());
			}

			// complex lexemes
			else if (IsNum(m_current_char)) {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeNumber());
			}
			else if (IsAlpha(m_current_char)) {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeIdentifier());
			}
			else if (m_current_char == '"') {
				m_pos.start = m_pos.end;
				result.tokenArray.push_back(makeString());
			}

			else {
				// Return an error
				Err err = { m_pos.copy(), Err::Type::IllegalCharErr, str("'") + m_current_char + "' is an invalid character" };
				return { {}, err };
			}
		}

		// create 'End Of File' token
		result.tokenArray.emplace_back("EoF", m_pos.copy(), Token::Type::EoF);

		return result;
	}

	void Lexer::advance() {
		m_pos.advance(m_current_char);
		m_current_char = (m_pos.end < m_inputText.length()) ? m_inputText[m_pos.end] : '\0';
	}

	char Lexer::peek(i32 offset) {
		char result = '\0';

		if (static_cast<u64>(m_pos.end + offset) < m_inputText.length()) {
			result = m_inputText[m_pos.end + offset];
		}
		return result;
	}

	Token Lexer::makeNumber() {

		i32 dotCnt = 0;

		// get all the characteres that make up the number
		while (IsNum(m_current_char) || m_current_char == '.') {
			if (m_current_char == '.') {
				if (dotCnt == 0 && IsNum(peek(1))) {
					dotCnt += 1;
				}
				else {
					break;
				}
			}
			advance();
		}

		// create the token
		Token tok = {};
		tok.type = (dotCnt == 0) ? Token::Type::INT : Token::Type::FLOAT;
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.positiion = m_pos.copy();

		return tok;
	}
	Token Lexer::makeString() {

		// move past the 1st quotation mark
		advance();

		// advance till we get to the next quotation mark
		while (m_current_char != '"') {
			advance();
		}

		// move past the 2nd quotation mark.
		advance();


		// create the token
		Token tok = {};
		tok.type = Token::Type::STRING;
		tok.value = m_inputText.substr(m_pos.start + 1, m_pos.end - m_pos.start - 2);
		tok.positiion = m_pos.copy();

		return tok;
	}
	Token Lexer::makeIdentifier() {

		// advance till we get to a character that can't be part of the identifier.
		while (IsAlpha(m_current_char) || IsNum(m_current_char)) {
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = (contains(tok.value, KEYWORDS)) ? Token::Type::KEYWORD : Token::Type::IDENTIFIER;
		tok.positiion = m_pos.copy();

		return tok;
	}

	Token Lexer::makeEQ() {

		// move past current character
		advance();

		// get the token type
		Token::Type type = Token::Type::EQ;
		if (m_current_char == '=') {
			type = Token::Type::EE;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = type;
		tok.positiion = m_pos.copy();
		m_pos.start = m_pos.end;

		return tok;
	}
	Token Lexer::makeBANG() {

		// move past current character
		advance();

		// get the token type
		Token::Type type = Token::Type::BANG;
		if (m_current_char == '=') {
			type = Token::Type::NE;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = type;
		tok.positiion = m_pos.copy();
		m_pos.start = m_pos.end;

		return tok;
	}
	Token Lexer::makeGT() {

		// move past current character
		advance();

		// get the token type
		Token::Type type = Token::Type::GT;
		if (m_current_char == '=') {
			type = Token::Type::GTE;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = type;
		tok.positiion = m_pos.copy();
		m_pos.start = m_pos.end;

		return tok;
	}
	Token Lexer::makeLT() {

		// move past current character
		advance();

		// get the token type
		Token::Type type = Token::Type::LT;
		if (m_current_char == '=') {
			type = Token::Type::LTE;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = type;
		tok.positiion = m_pos.copy();
		m_pos.start = m_pos.end;

		return tok;
	}
	Token Lexer::makeDOT() {

		// move past current character
		advance();

		// get the token type
		Token::Type type = Token::Type::DOT;
		if (m_current_char == '.') {
			type = Token::Type::DOTDOT;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = type;
		tok.positiion = m_pos.copy();
		m_pos.start = m_pos.end;

		return tok;
	}
	Token Lexer::makeMINUS() {

		// move past current character
		advance();

		// get the token type
		Token::Type type = Token::Type::MINUS;
		if (m_current_char == '>') {
			type = Token::Type::ARROW;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = type;
		tok.positiion = m_pos.copy();
		m_pos.start = m_pos.end;

		return tok;
	}
	Token Lexer::makeMUL() {

		// move past current character
		advance();

		// get the token type
		Token::Type type = Token::Type::MUL;
		if (m_current_char == '*') {
			type = Token::Type::POW;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = m_inputText.substr(m_pos.start, m_pos.end - m_pos.start);
		tok.type = type;
		tok.positiion = m_pos.copy();
		m_pos.start = m_pos.end;

		return tok;
	}

} // cg