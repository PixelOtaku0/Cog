#include <lexer.hpp>

namespace cg {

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
		: value(val), positiion(pos), type(typ) {}

	bool Token::matches(Type t, str v) const {
		return (type == t) && (value == v);
	}

	str Token::TypeToStr(Type t) {

		switch (t) {
		case Token::Type::NIL: return "NIL"; break;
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

} // cg