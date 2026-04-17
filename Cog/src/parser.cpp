#include <parser.hpp>
#include <utils.hpp>

namespace cg {

	// Node
	str Node::TypeToStr(Type type) {

		switch (type) {
		case Type::NilNode: return "NilNode"; break;
		case Type::NumNode: return "NumNode"; break;
		case Type::StrNode: return "StrNode"; break;
		case Type::UnaryOpNode: return "UnaryOpNode"; break;
		case Type::BinOpNode: return "BinOpNode"; break;
		case Type::CallNode: return "CallNode"; break;
		case Type::TernaryOpNode: return "TernaryOpNode"; break;
		case Type::GetItemNode: return "GetItemNode"; break;
		case Type::GroupNode: return "GroupNode"; break;
		case Type::VarAccessNode: return "VarAccessNode"; break;
		case Type::VarAssignNode: return "VarAssignNode"; break;
		case Type::IfNode: return "IfNode"; break;
		case Type::WhileNode: return "WhileNode"; break;
		case Type::BlockNode: return "BlockNode"; break;
		case Type::ReturnNode: return "ReturnNode"; break;
		case Type::FnDefNode: return "FnDefNode"; break;
		case Type::VarDeclareNode: return "VarDeclareNode"; break;
		}

		ASSERT(0, "Invalid Node Type!!!");
		return "";
	}


	// SyntaxTree
	u32 SyntaxTree::NilNode() {
		u32 index = m_nodes.size();

		Node node = {};
		node.type = Node::Type::NilNode;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.pos = { 0, 0, 0, 1 };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::NumNode(Token tok) {
		u32 index = m_nodes.size();

		Node node = {};
		node.type = Node::Type::NumNode;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.pos = tok.position;
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::StrNode(Token tok) {
		u32 index = m_nodes.size();

		Node node = {};
		node.type = Node::Type::StrNode;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.pos = tok.position;
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::VarAccessNode(Token tok) {
		u32 index = m_nodes.size();

		Node node = {};
		node.type = Node::Type::VarAccessNode;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.pos = tok.position;
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::UnaryOpNode(Token op, u32 operand) {
		u32 index = m_nodes.size();
		Node::UnaryOp unaryOp = { operand };

		Node node = {};
		node.type = Node::Type::UnaryOpNode;
		node.data = unaryOp;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = op;
		dbg.pos = { op.position.start, m_debugInfo[operand].pos.end, op.position.col, op.position.line};
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::BinOpNode(Token op, u32 left_operand, u32 right_operand) {
		u32 index = m_nodes.size();
		Node::BinaryOp binOp = { left_operand, right_operand };

		Node node = {};
		node.type = Node::Type::BinOpNode;
		node.data = binOp;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = op;
		dbg.pos = { m_debugInfo[left_operand].pos.start, m_debugInfo[right_operand].pos.end, op.position.col, op.position.line };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::CallNode(u32 callee, u32 start, u32 count) {
		u32 index = m_nodes.size();
		Node::Call call = { callee, start, count };

		Node node = {};
		node.type = Node::Type::CallNode;
		node.data = call;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = m_debugInfo[callee].op_tok;
		dbg.pos = { m_debugInfo[callee].pos.start, m_debugInfo[m_args[start + count - 1]].pos.end, m_debugInfo[callee].pos.col, m_debugInfo[callee].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::VarAssignNode(u32 target, u32 expression) {
		u32 index = m_nodes.size();
		Node::Assignment assignment = { target, expression };

		Node node = {};
		node.type = Node::Type::VarAssignNode;
		node.data = assignment;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = m_debugInfo[target].op_tok;
		dbg.pos = { m_debugInfo[target].pos.start, m_debugInfo[expression].pos.end, m_debugInfo[target].pos.col, m_debugInfo[target].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::TernaryOpNode(u32 condition, u32 then_expr, u32 else_expr) {
		u32 index = m_nodes.size();
		Node::Ternary ternary = { condition, then_expr, else_expr };

		Node node = {};
		node.type = Node::Type::TernaryOpNode;
		node.data = ternary;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = m_debugInfo[condition].op_tok;
		dbg.pos = { m_debugInfo[condition].pos.start, m_debugInfo[else_expr].pos.end, m_debugInfo[condition].pos.col, m_debugInfo[condition].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::GetItemNode(u32 target, u32 idx) {
		u32 index = m_nodes.size();
		Node::GetItem getItem = { target, idx };

		Node node = {};
		node.type = Node::Type::GetItemNode;
		node.data = getItem;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = m_debugInfo[target].op_tok;
		dbg.pos = { m_debugInfo[target].pos.start, m_debugInfo[target].pos.end, m_debugInfo[target].pos.col, m_debugInfo[target].pos.line };
		m_debugInfo.push_back(dbg);
		
		return index;
	}
	u32 SyntaxTree::GroupItemNode(u32 start, u32 count) {
		u32 index = m_nodes.size();
		Node::Group group = { start, count };

		Node node = {};
		node.type = Node::Type::GroupNode;
		node.data = group;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = m_debugInfo[m_args[start]].op_tok;
		dbg.pos = { m_debugInfo[m_args[start]].pos.start, m_debugInfo[m_args[start + count - 1]].pos.end, m_debugInfo[m_args[start]].pos.col, m_debugInfo[m_args[start]].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}


	str SyntaxTree::ToString(str& inputText) {
		return NodeDump(m_root, inputText, 0);
	}
	str SyntaxTree::NodeDump(u32 index, str& inputText, u32 indent) {
		std::stringstream ss;
		Node& n = m_nodes[index];
		DBG& dbg = m_debugInfo[index];

		auto getIndent = [](u64 lvl) -> str { ; return str(lvl, '\t'); };

		// 1. display "Header" (Node Type and immediate value/operator)
		ss << getIndent(indent) << "[\033[1;33m" << Node::TypeToStr(n.type) << "\033[0m]";


		// 2. display "Info" (Add extra information based on the node type)
		switch (n.type) {

		case Node::Type::NumNode:
		case Node::Type::StrNode:
		case Node::Type::VarAccessNode:
			ss << ": \033[1;32m" << vstr(inputText).substr(dbg.pos.start, dbg.pos.end - dbg.pos.start) << "\033[0m";
			break;

		case Node::Type::UnaryOpNode:
		case Node::Type::BinOpNode:
			ss << ": " << dbg.op_tok.value;
			break;

		default:
			break;
		}
		ss << "\n";


		// 3. display "Children"
		if (std::holds_alternative<Node::UnaryOp>(n.data)) {
			auto& d = std::get<Node::UnaryOp>(n.data);
			ss << NodeDump(d.operand, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::BinaryOp>(n.data)) {
			auto& d = std::get<Node::BinaryOp>(n.data);
			ss << NodeDump(d.left_operand, inputText, indent + 1);
			ss << NodeDump(d.right_operand, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::Assignment>(n.data)) {
			auto& d = std::get<Node::Assignment>(n.data);

			// display "variable"
			ss << getIndent(indent + 1) << "Variable:\n";
			ss << NodeDump(d.target, inputText, indent + 2);

			// display "expression"
			ss << getIndent(indent + 1) << "Expression:\n";
			ss << NodeDump(d.expression, inputText, indent + 2);
		}
		else if (std::holds_alternative<Node::Ternary>(n.data)) {
			auto& d = std::get<Node::Ternary>(n.data);

			// display "then expression"
			ss << getIndent(indent + 1) << "Then Expression:\n";
			ss << NodeDump(d.then_expr, inputText, indent + 2);

			// display "else expression"
			ss << getIndent(indent + 1) << "Else Expression:\n";
			ss << NodeDump(d.else_expr, inputText, indent + 2);
		}
		else if (std::holds_alternative<Node::Call>(n.data)) {
			auto& d = std::get<Node::Call>(n.data);

			// display "callee"
			ss << getIndent(indent + 1) << "Callee:\n";
			ss << NodeDump(d.callee, inputText, indent + 2);

			// diplay "args"
			ss << getIndent(indent + 1) << "Args [\033[1;36m" << d.count << "\033[0m]\n";
			for (u64 i = 0; i < d.count; i++) {
				this;
				ss << NodeDump(m_args[d.start + i], inputText, indent + 2);
			}
		}
		else if (std::holds_alternative<Node::GetItem>(n.data)) {
			auto& d = std::get<Node::GetItem>(n.data);

			// display "index"
			ss << getIndent(indent + 1) << "Index:\n";
			ss << NodeDump(d.index, inputText, indent + 2);
		}
		else if (std::holds_alternative<Node::Group>(n.data)) {
			auto& d = std::get<Node::Group>(n.data);

			// diplay "group"
			ss << getIndent(indent + 1) << "Group [\033[1;36m" << d.count << "\033[0m]\n";
			for (u64 i = 0; i < d.count; i++) {
				this;
				ss << NodeDump(m_args[d.start + i], inputText, indent + 2);
			}
		}

		// 4. return the stream as a string
		return ss.str();
	}



	// Parse Result
	u32 ParseResult::Register(ParseResult r) {
		if (r.err) {
			err = r.err;
			return 0;
		}
		return r.node;
	}
	ParseResult ParseResult::Success(u32 n) {
		node = n;
		return SELF;
	}
	ParseResult ParseResult::Failure(Err e) {
		err = e;
		return SELF;
	}



	// Parser
	Parser::Parser(std::vector<Token> tokenArray) : m_tokenArray(tokenArray) {
		advance();
	}

	std::pair<SyntaxTree, Err> Parser::parse() {

		ParseResult result = stmt();

		if (result.err) {
			std::cout << result.err.ToString() << std::endl;
		}

		std::cout << "\nsyntax tree nodes:\n";
		for (auto& n : m_SyntaxTree.m_nodes) {
			std::cout << Node::TypeToStr(n.type) << std::endl;
		}

		if (result.err) return std::pair<SyntaxTree, Err>({}, result.err);
		m_SyntaxTree.m_root = result.node;
		return std::pair<SyntaxTree, Err>(m_SyntaxTree, {});
	}

	void Parser::advance() {
		if (m_tokenIndex < static_cast<i64>(m_tokenArray.size())) m_tokenIndex += 1;
		m_currentToken = m_tokenArray[m_tokenIndex];
	}

	u32 Parser::lbp(Token tok) {
		u32 result = 0;

		// TODO: add the binary operators
		switch (tok.type) {
		case Token::Type::EQ:		result = 1; break;
		case Token::Type::QUERY:	result = 2; break;
		case Token::Type::OR:		result = 3; break;
		case Token::Type::AND:		result = 4; break;
		case Token::Type::EE:		result = 5; break;
		case Token::Type::NE:		result = 5; break;
		case Token::Type::GT:		result = 6; break;
		case Token::Type::LT:		result = 6; break;
		case Token::Type::GTE:		result = 6; break;
		case Token::Type::LTE:		result = 6; break;
		case Token::Type::PLUS:		result = 7; break;
		case Token::Type::MINUS:	result = 7; break;
		case Token::Type::MUL:		result = 8; break;
		case Token::Type::DIV:		result = 8; break;
		case Token::Type::POW:		result = 8; break;
		case Token::Type::MOD:		result = 9; break;
		case Token::Type::DOT:		result = 10; break;
		case Token::Type::LPARENTH: result = 10; break;
		case Token::Type::LSQUARE:	result = 10; break;
		}

		return result;
	}
	ParseResult Parser::expr(u32 rbp) {
		ParseResult result = {};

		// 0. get the current token.
		Token tok = m_currentToken;
		advance();

		// 1. handle prefix expressions (NUD)
		u32 lhs = result.Register(nud(tok));
		if (result.err) return result;

		// 2. handle infix and postfix expressions (LED)
		while (lbp(m_currentToken) > rbp) {
			tok = m_currentToken;
			advance();

			lhs = result.Register(led(tok, lhs));
			if (result.err) return result;
		}

		// 3. return node
		return result.Success(lhs);
	}
	ParseResult Parser::nud(Token tok) {
		ParseResult result = {};

		if (tok.type == Token::Type::INT || tok.type == Token::Type::FLOAT) {
			return result.Success(m_SyntaxTree.NumNode(tok));

		}
		else if (tok.type == Token::Type::STRING) {
			return result.Success(m_SyntaxTree.StrNode(tok));

		}
		else if (tok.type == Token::Type::IDENTIFIER) {
			return result.Success(m_SyntaxTree.VarAccessNode(tok));
		}
		else if (contains(tok.type, { Token::Type::PLUS, Token::Type::MINUS, Token::Type::NOT })) {
			u32 operand = result.Register(expr());
			if (result.err) return result;
			return result.Success(m_SyntaxTree.UnaryOpNode(tok, operand));

		}
		else if (tok.type == Token::Type::LPARENTH) {
			u32 _expr = result.Register(expr());
			if (m_currentToken.type == Token::Type::RPARENTH) {
				advance();
				return result.Success(_expr);
			}
			return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ')'" });
		}
		else if (tok.type == Token::Type::LSQUARE) {
			u32 start = 0;
			u32 count = 0;
			std::vector<u32> args;

			if (m_currentToken.type != Token::Type::RSQUARE) {
				args.push_back(result.Register(expr()));
				if (result.err) return result;

				while (m_currentToken.type == Token::Type::COMMA) {
					advance();

					args.push_back(result.Register(expr()));
					if (result.err) return result;
				}
			}

			if (m_currentToken.type == Token::Type::RSQUARE) {
				advance();

				// push args into args vector in a contigueous fashion
				start = m_SyntaxTree.m_args.size();
				count = args.size();
				for (u64 i = 0; i < args.size(); i++) m_SyntaxTree.m_args.push_back(args[i]);

				return result.Success(m_SyntaxTree.GroupItemNode(start, count));
			}
			return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ']'" });
		}

		// Make error
		return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected INT, FLOAT, STRING, IDENTIFIER, '+', '-', '(', or '['" });
	}
	ParseResult Parser::led(Token tok, u32 lhs) {
		ParseResult result = {};

		if (contains(tok.type, {
				Token::Type::OR, Token::Type::AND, Token::Type::EE,
				Token::Type::NE, Token::Type::GT, Token::Type::LT,
				Token::Type::GTE, Token::Type::LTE, Token::Type::PLUS,
				Token::Type::MINUS, Token::Type::MUL, Token::Type::DIV,
				Token::Type::POW, Token::Type::MOD
			})) {
			u32 rhs = result.Register(expr(lbp(tok)));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.BinOpNode(tok, lhs, rhs));

		}
		else if (tok.type == Token::Type::POW) {
			u32 rhs = result.Register(expr(lbp(tok) - 1));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.BinOpNode(tok, lhs, rhs));

		}
		else if (tok.type == Token::Type::EQ) {
			u32 rhs = result.Register(expr());
			if (result.err) return result;
			return result.Success(m_SyntaxTree.VarAssignNode(lhs, rhs));

		}
		else if (tok.type == Token::Type::QUERY) {
			u32 then_expr = result.Register(expr());
			if (result.err) return result;

			if (m_currentToken.type == Token::Type::COLON) {
				advance();

				u32 else_expr = result.Register(expr(lbp(tok) - 1));
				if (result.err) return result;
				return result.Success(m_SyntaxTree.TernaryOpNode(lhs, then_expr, else_expr));
			}

			return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ':'" });
		}
		else if (tok.type == Token::Type::LSQUARE) {
			u32 idx = result.Register(expr());
			if (result.err) return result;

			if (m_currentToken.type == Token::Type::RSQUARE) {
				return result.Success(m_SyntaxTree.GetItemNode(lhs, idx));
			}

			return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ']'" });
		}
		else if (tok.type == Token::Type::LPARENTH) {
			u32 start = 0;
			u32 count = 0;
			std::vector<u32> args;

			if (m_currentToken.type != Token::Type::RPARENTH) {
				args.push_back(result.Register(expr()));
				if (result.err) return result;

				while (m_currentToken.type == Token::Type::COMMA) {
					advance();

					args.push_back(result.Register(expr()));
					if (result.err) return result;
				}
			}

			if (m_currentToken.type == Token::Type::RPARENTH) {
				advance();

				// push args into args vector in a contigueous fashion
				start = m_SyntaxTree.m_args.size();
				count = args.size();
				for (u64 i = 0; i < args.size(); i++) m_SyntaxTree.m_args.push_back(args[i]);

				return result.Success(m_SyntaxTree.CallNode(lhs, start, count));
			}
			return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ')'" });
		}

		return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected an operator e.g. '=', '?', '||', '&&', '==', '!=', '<', '>', '<=', '>=', '+', '-', '*', '/', '%', '**', '!', '-', '.', '(', or '['" });
	}


	ParseResult Parser::stmt() {
		ParseResult result = {};

		return expr_stmt();
	}
	ParseResult Parser::expr_stmt() {
		ParseResult result = {};

		// 1. parse expression via Pratt-Parser
		u32 _expr = result.Register(expr());
		if (result.err) return result;

		// 2. check for a semi-colon
		if (m_currentToken.type == Token::Type::SEMICOLON) {
			advance();
			return result.Success(_expr);
		}
		return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ';'" });
	}
	ParseResult Parser::let_stmt() {
		ParseResult result = {};
		return result;
	}
	ParseResult Parser::if_stmt() {
		ParseResult result = {};
		return result;
	}
	ParseResult Parser::for_stmt() {
		ParseResult result = {};
		return result;
	}
	ParseResult Parser::while_stmt() {
		ParseResult result = {};
		return result;
	}
	ParseResult Parser::return_stmt() {
		ParseResult result = {};
		return result;
	}
	ParseResult Parser::block_stmt() {
		ParseResult result = {};
		return result;
	}
} // cg