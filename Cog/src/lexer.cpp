#include <lexer.hpp>
#include <utils.hpp>

namespace cg {

	// Keywords
	const std::array<str, KeywordCount> KEYWORDS = {
		"let",
		"if",
		"elif",
		"else",
		"while",
		"pass",
		"continue",
		"break",
		"for",
		"in",
		"fn",
		"return",
	};

	const std::unordered_map<str, Token::Type> literalTypes = {
			{ "nil", Token::Type::NIL },
			{ "true", Token::Type::TRUE },
			{ "false", Token::Type::FALSE },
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
		: value(val), position(pos), type(typ) {
	}

	bool Token::matches(Type t, str v) const {
		return (type == t) && (value == v);
	}

	str Token::TypeToStr(Type t) {

		switch (t) {

		case Token::Type::NIL: return "NIL"; break;
		case Token::Type::TRUE: return "TRUE"; break;
		case Token::Type::FALSE: return "FALSE"; break;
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

		case Token::Type::BIT_AND: return "BIT_AND"; break;
		case Token::Type::BIT_OR: return "BIT_OR"; break;
		case Token::Type::BIT_XOR: return "BIT_XOR"; break;
		case Token::Type::BIT_NOT: return "BIT_NOT"; break;
		case Token::Type::BIT_LSHFT: return "BIT_LSHFT"; break;
		case Token::Type::BIT_RSHFT: return "BIT_RSHFT"; break;

		case Token::Type::NOT: return "NOT"; break;
		case Token::Type::AND: return "AND"; break;
		case Token::Type::OR: return "OR"; break;

		case Token::Type::EQ: return "EQ"; break;
		case Token::Type::EE: return "EE"; break;
		case Token::Type::NE: return "NE"; break;
		case Token::Type::GT: return "GT"; break;
		case Token::Type::LT: return "LT"; break;
		case Token::Type::GTE: return "GTE"; break;
		case Token::Type::LTE: return "LTE"; break;

		case Token::Type::QUERY: return "QUERY"; break;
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

		m_inputText += '\0';
		m_current_char = m_inputText[0];
		m_pos = { 0, 0, 0, 1 };
	}

	LexerResult Lexer::genTokens() {
		LexerResult result = {};

		while (m_pos.end < m_inputText.length()) {

			//=============== SKIP WHITESPACE and COMMENTS ===============
			if (contains(m_current_char, { ' ', '\n', '\t' })) {
				advance();
			}
			else if (m_current_char == '#') {
				while (m_current_char != '\n' && m_current_char != '\0') advance();
				if (m_current_char != '\n' && m_current_char != '\0') advance();
			}

			//===================== GET THE LEXEMES ======================

			// single character lexemes
			else if (m_current_char == '(')	result.tokenArray.emplace_back(makeOneCharToken(Token::Type::LPARENTH));
			else if (m_current_char == ')')	result.tokenArray.emplace_back(makeOneCharToken(Token::Type::RPARENTH));
			else if (m_current_char == '[') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::LSQUARE));
			else if (m_current_char == ']') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::RSQUARE));
			else if (m_current_char == '{') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::LCURL));
			else if (m_current_char == '}') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::RCURL));
			else if (m_current_char == '+') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::PLUS));
			else if (m_current_char == '/') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::DIV));
			else if (m_current_char == '%') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::MOD));
			else if (m_current_char == '^') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::BIT_XOR));
			else if (m_current_char == '~') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::BIT_NOT));
			else if (m_current_char == '?') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::QUERY));
			else if (m_current_char == ',') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::COMMA));
			else if (m_current_char == ':') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::COLON));
			else if (m_current_char == ';') result.tokenArray.emplace_back(makeOneCharToken(Token::Type::SEMICOLON));

			// two character lexemes
			else if (m_current_char == '=') result.tokenArray.push_back(makeTwoCharToken(Token::Type::EQ, '=', Token::Type::EE));
			else if (m_current_char == '!') result.tokenArray.push_back(makeTwoCharToken(Token::Type::NOT, '=', Token::Type::NE));
			else if (m_current_char == '&') result.tokenArray.push_back(makeTwoCharToken(Token::Type::BIT_AND, '&', Token::Type::AND));
			else if (m_current_char == '|') result.tokenArray.push_back(makeTwoCharToken(Token::Type::BIT_OR, '|', Token::Type::OR));
			else if (m_current_char == '.') result.tokenArray.push_back(makeTwoCharToken(Token::Type::DOT, '.', Token::Type::DOTDOT));
			else if (m_current_char == '-') result.tokenArray.push_back(makeTwoCharToken(Token::Type::MINUS, '>', Token::Type::ARROW));
			else if (m_current_char == '*') result.tokenArray.push_back(makeTwoCharToken(Token::Type::MUL, '*', Token::Type::POW));

			// TODO: find a more eligant way to deal with these. I need to add the '>>' and '<<' operators
			else if (m_current_char == '>') {

				// update the start
				m_pos.start = m_pos.end;

				// move past current character
				advance();

				// get the token type
				Token::Type type = Token::Type::GT;
				if (m_current_char == '=') {
					type = Token::Type::GTE;
					advance();
				}
				else if (m_current_char == '>') {
					type = Token::Type::BIT_RSHFT;
					advance();
				}

				// create the token
				Token tok = {};
				tok.value = getView((type != Token::Type::GT) ? 2 : 1);
				tok.type = type;
				tok.position = m_pos.copy();

				// add to token array
				result.tokenArray.push_back(tok);

			}
			else if (m_current_char == '<') {

				// update the start
				m_pos.start = m_pos.end;

				// move past current character
				advance();

				// get the token type
				Token::Type type = Token::Type::LT;
				if (m_current_char == '=') {
					type = Token::Type::LTE;
					advance();
				}
				else if (m_current_char == '<') {
					type = Token::Type::BIT_LSHFT;
					advance();
				}

				// create the token
				Token tok = {};
				tok.value = getView((type != Token::Type::LT) ? 2 : 1);
				tok.type = type;
				tok.position = m_pos.copy();

				// add to token array
				result.tokenArray.push_back(tok);

			}

			// multi-character lexemes
			else if (IsNum(m_current_char)) result.tokenArray.push_back(makeNumber());
			else if (IsAlpha(m_current_char)) result.tokenArray.push_back(makeIdentifier());
			else if (m_current_char == '"') result.tokenArray.push_back(makeString());

			// end of file
			else if (m_current_char == '\0') {
				result.tokenArray.emplace_back(makeOneCharToken(Token::Type::EoF));
				break;
			}

			// invalid character
			else {
				Err err = { m_pos.copy(), Err::Type::IllegalCharErr, str("'") + m_current_char + "' is an invalid character" };
				return { {}, err };
			}
		}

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

	vstr Lexer::getView(u64 size) {
		return vstr(m_inputText).substr(m_pos.start, size);
	}

	Token Lexer::makeNumber() {

		// update the start
		m_pos.start = m_pos.end;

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
		tok.value = getView(m_pos.end - m_pos.start);
		tok.position = m_pos.copy();

		return tok;
	}
	Token Lexer::makeString() {

		// update the start (In the case of strings, we have to account for the quotes)
		m_pos.start = m_pos.end + 1;

		// move past the 1st quotation mark
		advance();

		// advance till we get to the next quotation mark
		while (m_current_char != '"' && m_current_char != '\0') {
			advance();
		}

		// create the token
		Token tok = {};
		tok.type = Token::Type::STRING;
		tok.value = getView(m_pos.end - m_pos.start - 2);
		tok.position = m_pos.copy();

		// move past the 2nd quotation mark
		advance();

		return tok;
	}
	Token Lexer::makeIdentifier() {

		// update the start
		m_pos.start = m_pos.end;

		// advance till we get to a character that can't be part of the identifier.
		while (IsAlpha(m_current_char) || IsNum(m_current_char)) {
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = getView(m_pos.end - m_pos.start);

		if (contains(tok.value, KEYWORDS)) {
			tok.type = Token::Type::KEYWORD;
		}
		else if (literalTypes.find(str(tok.value)) != literalTypes.end()) {
			tok.type = literalTypes.at(str(tok.value));
		}
		else {
			tok.type = Token::Type::IDENTIFIER;
		}

		tok.type = (contains(tok.value, KEYWORDS)) ? Token::Type::KEYWORD : Token::Type::IDENTIFIER;
		tok.position = m_pos.copy();

		return tok;
	}
	Token Lexer::makeOneCharToken(Token::Type T) {

		// update the start
		m_pos.start = m_pos.end;

		// move past the current token
		advance();

		// create the token
		Token tok = {};
		tok.value = getView(1);
		tok.type = T;
		tok.position = m_pos.copy();

		return tok;

	}
	Token Lexer::makeTwoCharToken(Token::Type T1, char check, Token::Type T2) {

		// update the start
		m_pos.start = m_pos.end;

		// move past current character
		advance();

		// get the token type
		Token::Type type = T1;
		if (m_current_char == check) {
			type = T2;
			advance();
		}

		// create the token
		Token tok = {};
		tok.value = getView((type == T1) ? 1 : 2);
		tok.type = type;
		tok.position = m_pos.copy();

		return tok;

	}

} // cg