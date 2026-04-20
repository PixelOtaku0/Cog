#include <error.hpp>
#include <lexer.hpp>

namespace cg {

	// Err
	Err::Err(Position pos, Type type, str description) {
		std::stringstream ss;

		// Format error
		ss << "\033[31m";
		ss << TypeToStr(type) << ": " << description << "\n";
		ss << "line: " << pos.line << " col: " << pos.col << "\n";
		ss << "\033[0m";

		m_msg = ss.str();
	}

	str Err::TypeToStr(Type t) {

		switch (t) {
		case Err::Type::IllegalCharErr: return "IllegalCharErr"; break;
		case Err::Type::InvalidSyntaxErr: return "InvalidSyntaxErr"; break;
		case Err::Type::CompileErr: return "CompileErr"; break;
		case Err::Type::RuntimeErr: return "RuntimeErr"; break;
		default: break;
		}

		ASSERT(0, "Invalid Error Type!");
		return "";
	}

} // cg