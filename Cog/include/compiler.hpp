#pragma once

#include "core.hpp"
#include "error.hpp"
#include "lexer.hpp"
#include "parser.hpp"

namespace cg {

	struct CompileConfig {
		str path = "<stdin>";
		str source = "";
	};


	class Compiler {
	public:
		Compiler() = delete;
		Compiler(CompileConfig& config);

		// compile the source code into a program
		void compile();

	private:
		str path = "<stdin>";
		str source = "";
		std::vector<Token> m_tokenArray;
	};

} // cg