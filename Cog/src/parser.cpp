#include <parser.hpp>
#include <utils.hpp>

namespace cg {

#pragma region Nodes

	// Node
	str Node::TypeToStr(Type type) {

		switch (type) {
		case Type::NilNode: return "NilNode"; break;
		case Type::BoolNode: return "BoolNode"; break;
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
		case Type::ForNode: return "ForNode"; break;
		case Type::WhileNode: return "WhileNode"; break;
		case Type::BlockNode: return "BlockNode"; break;
		case Type::BreakNode: return "BreakNode"; break;
		case Type::ContinueNode: return "ContinueNode"; break;
		case Type::ReturnNode: return "ReturnNode"; break;
		case Type::FnDefNode: return "FnDefNode"; break;
		case Type::VarDeclareNode: return "VarDeclareNode"; break;
		}

		ASSERT(0, "Invalid Node Type!!!");
		return "";
	}

	// SyntaxTree
	SyntaxTree::SyntaxTree(std::vector<Token>& tokens)
		: m_tokenArray(tokens) {
	}

	u32 SyntaxTree::NilNode() {
		u32 index = m_nodes.size();

		Node node = {};
		node.type = Node::Type::NilNode;
		m_nodes.push_back(node);

		DBG dbg = {};
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::BoolNode(bool value) {
		u32 index = m_nodes.size();
		Node::Bool boolean = { value };

		Node node = {};
		node.type = Node::Type::BoolNode;
		node.data = boolean;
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
		dbg.pos = { op.position.start, m_debugInfo[operand].pos.end, op.position.col, op.position.line };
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
		dbg.pos = { m_debugInfo[callee].pos.start, m_debugInfo[m_nodeIndices[start + count - 1]].pos.end, m_debugInfo[callee].pos.col, m_debugInfo[callee].pos.line };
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
		dbg.op_tok = m_debugInfo[m_nodeIndices[start]].op_tok;
		dbg.pos = { m_debugInfo[m_nodeIndices[start]].pos.start, m_debugInfo[m_nodeIndices[start + count - 1]].pos.end, m_debugInfo[m_nodeIndices[start]].pos.col, m_debugInfo[m_nodeIndices[start]].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}

	u32 SyntaxTree::VarDeclareNode(u32 start, u32 count) {
		u32 index = m_nodes.size();
		Node::VarDeclare decl = { start, count };

		Node node = {};
		node.type = Node::Type::VarDeclareNode;
		node.data = decl;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = m_debugInfo[m_nodeIndices[start]].op_tok;
		dbg.pos = { m_debugInfo[m_nodeIndices[start]].pos.start, m_debugInfo[m_nodeIndices[start + count - 1]].pos.end, m_debugInfo[m_nodeIndices[start]].pos.col, m_debugInfo[m_nodeIndices[start]].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::FnDefNode(u32 target, u32 start, u32 count, u32 body) {
		u32 index = m_nodes.size();
		Node::FnDef fnDef = { target, start, count, body };

		Node node = {};
		node.type = Node::Type::FnDefNode;
		node.data = fnDef;
		m_nodes.push_back(node);

		// remember, the target in this case is an identifier, not another node!

		DBG dbg = {};
		dbg.op_tok = m_tokenArray[m_identifierIndices[target]];
		dbg.pos = { m_tokenArray[m_identifierIndices[target]].position.start, m_debugInfo[body].pos.end, m_tokenArray[m_identifierIndices[target]].position.col, m_tokenArray[m_identifierIndices[target]].position.line };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::IfNode(u32 start, u32 count, u32 else_body) {
		u32 index = m_nodes.size();
		Node::IfStmt if_stmt = { start, count, else_body };

		Node node = {};
		node.type = Node::Type::IfNode;
		node.data = if_stmt;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.op_tok = m_debugInfo[m_nodeIndices[start]].op_tok;
		dbg.pos = { m_debugInfo[m_nodeIndices[start]].pos.start, m_debugInfo[(else_body != NodeNull) ? else_body : m_nodeIndices[start + count - 1]].pos.end, m_debugInfo[m_nodeIndices[start]].pos.col, m_debugInfo[m_nodeIndices[start]].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::ForNode(u32 init, u32 condition, u32 increment, u32 body) {
		u32 index = m_nodes.size();
		Node::ForStmt for_stmt = { init, condition, increment, body };

		Node node = {};
		node.type = Node::Type::ForNode;
		node.data = for_stmt;
		m_nodes.push_back(node);

		DBG dbg = {};
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::WhileNode(u32 condition, u32 body) {
		u32 index = m_nodes.size();
		Node::WhileStmt whileStmt = { condition, body };

		Node node = {};
		node.type = Node::Type::WhileNode;
		node.data = whileStmt;
		m_nodes.push_back(node);

		DBG dbg = {};
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::BreakNode() {
		u32 index = m_nodes.size();

		Node node = {};
		node.type = Node::Type::BreakNode;
		m_nodes.push_back(node);

		DBG dbg = {};
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::ContinueNode() {
		u32 index = m_nodes.size();

		Node node = {};
		node.type = Node::Type::ContinueNode;
		m_nodes.push_back(node);

		DBG dbg = {};
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::ReturnNode(u32 expression) {
		u32 index = m_nodes.size();
		Node::ReturnStmt returnStmt = { expression };

		Node node = {};
		node.type = Node::Type::ReturnNode;
		node.data = returnStmt;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.pos = m_debugInfo[expression].pos;
		m_debugInfo.push_back(dbg);

		return index;
	}
	u32 SyntaxTree::BlockNode(u32 start, u32 count) {
		u32 index = m_nodes.size();
		Node::Block block = { start, count };

		Node node = {};
		node.type = Node::Type::BlockNode;
		node.data = block;
		m_nodes.push_back(node);

		DBG dbg = {};
		dbg.pos = { m_debugInfo[m_nodeIndices[start]].pos.start, m_debugInfo[m_nodeIndices[start + count - 1]].pos.end, m_debugInfo[m_nodeIndices[start]].pos.col, m_debugInfo[m_nodeIndices[start]].pos.line };
		m_debugInfo.push_back(dbg);

		return index;
	}

	str SyntaxTree::ToString(str& inputText) {
		std::stringstream ss;

		// NodeDump every statement into the stream.
		for (u64 i = 0; i < m_statements.size(); i++) {
			ss << "\033[1;30m=============================================\033[0m" << " Stament " << i + 1 << " \033[1;30m=============================================\033[0m\n\n";
			ss << NodeDump(m_statements[i], inputText, 0) << "\n";
		}

		// return stream as a string
		return ss.str();
	}
	str SyntaxTree::NodeDump(u32 index, str& inputText, u32 indent) {
		std::stringstream ss;
		Node& n = m_nodes[index];
		DBG& dbg = m_debugInfo[index];

		auto getIndent = [](u64 lvl) -> str {; return str(lvl, '\t'); };

		// 1. display "Header" (Node Type and immediate value/operator)
		ss << getIndent(indent) << "[\033[1;33m" << Node::TypeToStr(n.type) << "\033[0m]";


		// 2. display "Info" (Add extra information based on the node type)
		switch (n.type) {

		case Node::Type::NilNode:
			ss << "\033[35m NIL\033[0m";
			break;
		case Node::Type::BreakNode:
			ss << "\033[36m BREAK\033[0m";
			break;
		case Node::Type::ContinueNode:
			ss << "\033[36m CONTINUE\033[0m";
			break;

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
		if (std::holds_alternative<Node::Bool>(n.data)) {
			auto& d = std::get<Node::Bool>(n.data);
			ss << getIndent(indent + 1) << (d.value ? "\033[1;32mTRUE\033[0m\n" : "\033[31mFALSE\033[0m\n");
		}
		else if (std::holds_alternative<Node::UnaryOp>(n.data)) {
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
			ss << getIndent(indent) << "Variable:\n";
			ss << NodeDump(d.target, inputText, indent + 1);

			// display "expression"
			ss << getIndent(indent) << "Expression:\n";
			ss << NodeDump(d.expression, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::Ternary>(n.data)) {
			auto& d = std::get<Node::Ternary>(n.data);

			// display "condition"
			ss << getIndent(indent) << "Case:\n";
			ss << NodeDump(d.condition, inputText, indent + 1);

			// display "then expression"
			ss << getIndent(indent) << "Then Expression:\n";
			ss << NodeDump(d.then_expr, inputText, indent + 1);

			// display "else expression"
			ss << getIndent(indent) << "Else Expression:\n";
			ss << NodeDump(d.else_expr, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::Call>(n.data)) {
			auto& d = std::get<Node::Call>(n.data);

			// display "callee"
			ss << getIndent(indent) << "Callee:\n";
			ss << NodeDump(d.callee, inputText, indent + 1);

			// diplay "args"
			ss << getIndent(indent) << "Args [\033[1;36m" << d.count << "\033[0m]:\n";
			for (u64 i = 0; i < d.count; i++) ss << NodeDump(m_nodeIndices[d.start + i], inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::GetItem>(n.data)) {
			auto& d = std::get<Node::GetItem>(n.data);

			// display "index"
			ss << getIndent(indent) << "Index:\n";
			ss << NodeDump(d.index, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::Group>(n.data)) {
			auto& d = std::get<Node::Group>(n.data);

			// diplay "group"
			ss << getIndent(indent) << "Group [\033[1;36m" << d.count << "\033[0m]:\n";
			for (u64 i = 0; i < d.count; i++) ss << NodeDump(m_nodeIndices[d.start + i], inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::VarDeclare>(n.data)) {
			auto& d = std::get<Node::VarDeclare>(n.data);

			// display "let statement"
			ss << getIndent(indent) << "Let Statement:\n";

			// diplay "declarations"
			for (u64 i = 0; i < d.count; i++) ss << NodeDump(m_nodeIndices[d.start + i], inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::Block>(n.data)) {
			auto& d = std::get<Node::Block>(n.data);

			// diplay "statements"
			ss << getIndent(indent) << "Statements [\033[1;36m" << d.count << "\033[0m]:\n";
			for (u64 i = 0; i < d.count; i++) ss << NodeDump(m_nodeIndices[d.start + i], inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::IfStmt>(n.data)) {
			auto& d = std::get<Node::IfStmt>(n.data);

			// diplay "if and elif" blocks
			for (u64 i = 0; i < d.count; i++) {

				// rememer, the cases and blocks are stored contiguously like so "..., case1, block1, case2, block2, caseN, blockN, ..." for the if and elif statements.
				if ((i % 2) == 1) {
					if (i == 1) {
						ss << getIndent(indent) << "If Block:\n";
					}
					else {
						ss << getIndent(indent) << "Else If Block:\n";
					}

					ss << getIndent(indent + 1) << "Case:\n";
					ss << NodeDump(m_nodeIndices[d.start + i - 1], inputText, indent + 1);

					ss << getIndent(indent + 1) << "Body:\n";
					ss << NodeDump(m_nodeIndices[d.start + i], inputText, indent + 1);
				}
			}

			// display "else" block (if it exists)
			if (d.else_body != NodeNull) {
				ss << getIndent(indent) << "Else Block:\n";
				ss << NodeDump(d.else_body, inputText, indent + 1);
			}
		}
		else if (std::holds_alternative<Node::WhileStmt>(n.data)) {
			auto& d = std::get<Node::WhileStmt>(n.data);

			// display "condition"
			ss << getIndent(indent + 1) << "Case:\n";
			ss << NodeDump(d.condition, inputText, indent + 1);

			// diplay "statements"
			ss << getIndent(indent + 1) << "Body:\n";
			ss << NodeDump(d.body, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::ReturnStmt>(n.data)) {
			auto& d = std::get<Node::ReturnStmt>(n.data);

			// diplay "statements"
			ss << NodeDump(d.expression, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::FnDef>(n.data)) {
			auto& d = std::get<Node::FnDef>(n.data);

			// display "function name"
			ss << getIndent(indent) << "Target : \033[1;32m" << m_tokenArray[m_identifierIndices[d.target]].value << "\033[0m\n";

			// diplay "args"
			ss << getIndent(indent) << "Args[\033[1;36m" << d.count << "\033[0m]: ";
			if (d.count > 0) {
				for (u64 i = 0; i < d.count - 1; i++) ss << m_tokenArray[m_identifierIndices[d.start + i]].value << ", ";
				ss << m_tokenArray[m_identifierIndices[d.start + d.count - 1]].value;
			}
			ss << "\n";

			// display "function body"
			ss << getIndent(indent) << "Block  :\n";
			ss << NodeDump(d.body, inputText, indent + 1);
		}
		else if (std::holds_alternative<Node::ForStmt>(n.data)) {
			auto& d = std::get<Node::ForStmt>(n.data);

			// display "init"
			ss << getIndent(indent + 1) << "Init:\n";
			if (d.init == NodeNull) {
				ss << getIndent(indent + 2) << "Empty\n";
			}
			else {
				ss << NodeDump(d.init, inputText, indent + 1);
			}

			// diplay "condition"
			ss << getIndent(indent + 1) << "Condition:\n";
			if (d.condition == NodeNull) {
				ss << getIndent(indent + 2) << "True\n";
			}
			else {
				ss << NodeDump(d.condition, inputText, indent + 1);
			}

			// display "increment"
			ss << getIndent(indent + 1) << "Increment:\n";
			if (d.increment == NodeNull) {
				ss << getIndent(indent + 2) << "0\n";
			}
			else {
				ss << NodeDump(d.increment, inputText, indent + 1);
			}

			// diplay "body"
			ss << getIndent(indent + 1) << "Body:\n";
			ss << NodeDump(d.body, inputText, indent + 2);
		}

		// 4. return the stream as a string
		return ss.str();
	}

#pragma endregion Nodes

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
	Parser::Parser(SyntaxTree& tree) : m_SyntaxTree(tree) {
		ASSERT((!m_SyntaxTree.m_tokenArray.empty()), "tokenArray is empty!!!");
		advance();
	}

	std::vector<Err> Parser::parse() {
		ParseResult result = {};
		std::vector<Err> errors;

		while (m_currentToken.type != Token::Type::EoF) {

			// 1. get the statement
			m_SyntaxTree.m_statements.push_back(result.Register(stmt()));

			// 2. check for errors, if found continue parsing from a place where we know there are no errors.
			if (result.err) {

				// store error
				errors.push_back(result.err);

				// keep advancing till we're in a safe position to continue parsing
				while (m_currentToken.type != Token::Type::EoF) {

					// we aren't at the start (1st token) and the previous token was a ';', we're most likely at the start of a new statement.
					if (m_tokenIndex && m_SyntaxTree.m_tokenArray[m_tokenIndex - 1].type == Token::Type::SEMICOLON) break;

					// we're at the start of a statement that starts with a keyword
					if (m_currentToken.type == Token::Type::KEYWORD && contains(str(m_currentToken.value), { str("let"), str("fn"), str("if"), str("for"), str("while"), str("return") })) break;
					
					// we are at the start of a new statement or we are at the end of a block.
					if (m_currentToken.type == Token::Type::RCURL) break;

					// move past bad token, we've already established that it is not the EoF token too.
					advance();
				}
			}
		}

		// return all the errors that have been gathered.
		return errors;
	}

	void Parser::advance() {
		if (m_tokenIndex < static_cast<i64>(m_SyntaxTree.m_tokenArray.size() - 1)) m_tokenIndex += 1;
		m_currentToken = m_SyntaxTree.m_tokenArray[m_tokenIndex];
	}
	Token Parser::peek(u64 offset) {
		return ((m_tokenIndex + offset) < m_SyntaxTree.m_tokenArray.size()) ? m_SyntaxTree.m_tokenArray[m_tokenIndex + offset] : m_SyntaxTree.m_tokenArray[m_tokenIndex];
	}

#pragma region ExpressionParser

	u32 Parser::lbp(Token tok) {
		u32 result = 0;

		// TODO: Actually fix this, I'm not 110% sure about the values I picked here
		switch (tok.type) {

			// Assignment Operator
		case Token::Type::EQ:			result = 1; break;

			// Ternary Operator
		case Token::Type::QUERY:		result = 2; break;

			// Logic Operators
		case Token::Type::OR:			result = 3; break;
		case Token::Type::AND:			result = 4; break;

			// Comparison Operators
		case Token::Type::EE:			result = 5; break;
		case Token::Type::NE:			result = 5; break;
		case Token::Type::GT:			result = 5; break;
		case Token::Type::LT:			result = 5; break;
		case Token::Type::GTE:			result = 5; break;
		case Token::Type::LTE:			result = 5; break;

			// Bitwise Operators
		case Token::Type::BIT_OR:		result = 6; break;
		case Token::Type::BIT_XOR:		result = 7; break;
		case Token::Type::BIT_AND:		result = 8; break;

			// Bit Shift Operators
		case Token::Type::BIT_LSHFT:	result = 9; break;
		case Token::Type::BIT_RSHFT:	result = 9; break;

			// Arithmatic Operators
		case Token::Type::PLUS:			result = 10; break;
		case Token::Type::MINUS:		result = 10; break;
		case Token::Type::MUL:			result = 11; break;
		case Token::Type::DIV:			result = 11; break;
		case Token::Type::MOD:			result = 11; break;
		case Token::Type::POW:			result = 12; break;

			// Access (Can be parsed but is NOT implemented yet)
		case Token::Type::DOT:			result = 13; break;

			// Call
		case Token::Type::LPARENTH:		result = 13; break;

			// Indexing
		case Token::Type::LSQUARE:		result = 13; break;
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

		// User Defined Literals
		if (tok.type == Token::Type::INT || tok.type == Token::Type::FLOAT) {
			return result.Success(m_SyntaxTree.NumNode(tok));

		}
		else if (tok.type == Token::Type::STRING) {
			return result.Success(m_SyntaxTree.StrNode(tok));

		}

		// Reserved Literals
		else if (tok.type == Token::Type::NIL) {
			return result.Success(m_SyntaxTree.NilNode());
		}
		else if (tok.type == Token::Type::TRUE) {
			return result.Success(m_SyntaxTree.BoolNode(true));
		}
		else if (tok.type == Token::Type::FALSE) {
			return result.Success(m_SyntaxTree.BoolNode(false));
		}

		// User Defined Identifiers
		else if (tok.type == Token::Type::IDENTIFIER) {
			return result.Success(m_SyntaxTree.VarAccessNode(tok));
		}
		else if (contains(tok.type, { Token::Type::PLUS, Token::Type::MINUS, Token::Type::NOT, Token::Type::BIT_NOT })) {
			u32 operand = result.Register(expr(UINT32_MAX));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.UnaryOpNode(tok, operand));

		}

		// Target/Function/Method Call
		else if (tok.type == Token::Type::LPARENTH) {
			u32 _expr = result.Register(expr());
			if (m_currentToken.type == Token::Type::RPARENTH) {
				advance();
				return result.Success(_expr);
			}
			return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ')'" });
		}

		// Item Grouping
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
				start = m_SyntaxTree.m_nodeIndices.size();
				count = args.size();
				for (u64 i = 0; i < args.size(); i++) m_SyntaxTree.m_nodeIndices.push_back(args[i]);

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
				Token::Type::OR, Token::Type::AND, Token::Type::EE, Token::Type::NE,
				Token::Type::GT, Token::Type::LT, Token::Type::GTE, Token::Type::LTE
			})) {
			u32 rhs = result.Register(expr(lbp(tok)));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.BinOpNode(tok, lhs, rhs));

		}
		else if (contains(tok.type, {
				Token::Type::BIT_OR, Token::Type::BIT_XOR, Token::Type::BIT_AND, Token::Type::BIT_LSHFT, Token::Type::BIT_RSHFT,
				Token::Type::PLUS, Token::Type::MINUS, Token::Type::MUL, Token::Type::DIV, Token::Type::MOD
			})) {

			// compund assignment operator
			if (m_currentToken.type == Token::Type::EQ) {
				advance();

				// get right hand expression
				u32 rhs = result.Register(expr());
				if (result.err) return result;

				// create binary operator
				rhs = m_SyntaxTree.BinOpNode(tok, lhs, rhs);

				// return a variable assignment
				return result.Success(m_SyntaxTree.VarAssignNode(lhs, rhs));
			}

			u32 rhs = result.Register(expr(lbp(tok)));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.BinOpNode(tok, lhs, rhs));

		}
		else if (tok.type == Token::Type::POW) {

			// compund assignment operator
			if (m_currentToken.type == Token::Type::EQ) {
				advance();

				// get right hand expression
				u32 rhs = result.Register(expr());
				if (result.err) return result;

				// create binary operator
				rhs = m_SyntaxTree.BinOpNode(tok, lhs, rhs);

				// return a variable assignment
				return result.Success(m_SyntaxTree.VarAssignNode(lhs, rhs));
			}

			u32 rhs = result.Register(expr(lbp(tok) - 1));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.BinOpNode(tok, lhs, rhs));

		}
		else if (tok.type == Token::Type::EQ) {
			u32 rhs = result.Register(expr(lbp(tok) - 1));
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
				advance();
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
				start = m_SyntaxTree.m_nodeIndices.size();
				count = args.size();
				for (u64 i = 0; i < args.size(); i++) m_SyntaxTree.m_nodeIndices.push_back(args[i]);

				return result.Success(m_SyntaxTree.CallNode(lhs, start, count));
			}
			return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ')'" });
		}

		return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected an operator e.g. '=', '?', '||', '&&', '==', '!=', '<', '>', '<=', '>=', '+', '-', '*', '/', '%', '**', '!', '-', '.', '(', or '['" });
	}

#pragma endregion ExpressionParser

#pragma region StatementParser

	ParseResult Parser::stmt() {
		ParseResult result = {};

		// check for a "keyword + value" pairs.
		if (m_currentToken.matches(Token::Type::KEYWORD, "let")) return let_stmt();
		if (m_currentToken.matches(Token::Type::KEYWORD, "fn")) return fndef_stmt();
		if (m_currentToken.matches(Token::Type::KEYWORD, "if")) return if_stmt();
		if (m_currentToken.matches(Token::Type::KEYWORD, "for")) return for_stmt();
		if (m_currentToken.matches(Token::Type::KEYWORD, "while")) return while_stmt();
		if (m_currentToken.matches(Token::Type::KEYWORD, "return")) return return_stmt();

		// check for lone keywords that only change the state of the VM
		if (m_currentToken.type == Token::Type::KEYWORD) return state_stmt();

		// check for block
		if (m_currentToken.type == Token::Type::LCURL) return block();

		// if the expression does not begin with a keyword.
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
	ParseResult Parser::fndef_stmt() {
		ParseResult result = {};
		Token tok = m_currentToken;
		advance();


		this;
		// make sure we're not in another function
		if (in_function) return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Cannot define a function within another function. All functions must be in the global scope" });
		in_function = true;


		// 1. get the identifier
		if (m_currentToken.type != Token::Type::IDENTIFIER) return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected an IDENTIFIER" });
		u32 target = m_SyntaxTree.m_identifierIndices.size();
		m_SyntaxTree.m_identifierIndices.push_back(m_tokenIndex);
		advance();

		// 2. get the parameters
		if (m_currentToken.type != Token::Type::LPARENTH) return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected '('" });
		advance();

		std::vector<u32> parameters;
		if (m_currentToken.type == Token::Type::IDENTIFIER) {
			parameters.push_back(m_tokenIndex);
			advance();

			while (m_currentToken.type == Token::Type::COMMA) {
				advance();

				if (m_currentToken.type == Token::Type::IDENTIFIER) {
					parameters.push_back(m_tokenIndex);
					advance();
				}
				else {
					return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected an IDENTIFIER" });
				}
			}
		}

		if (m_currentToken.type != Token::Type::RPARENTH) return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ')'" });
		advance();

		// 3. get the function body
		u32 body = result.Register(block());
		if (result.err) return result;

		u32 start = m_SyntaxTree.m_identifierIndices.size();
		u32 count = parameters.size();
		for (u64 i = 0; i < parameters.size(); i++) m_SyntaxTree.m_identifierIndices.push_back(parameters[i]);

		in_function = false;
		return result.Success(m_SyntaxTree.FnDefNode(target, start, count, body));
	}
	ParseResult Parser::let_stmt() {
		ParseResult result = {};
		advance();

		std::vector<u32> declarations;

		// 1. get the first declaration (this should be guaranteed after the 'let' keyword)
		declarations.push_back(result.Register(expr()));
		if (result.err) return result;

		// 2. get the other declarations
		while (m_currentToken.type == Token::Type::COMMA) {
			advance();
			declarations.push_back(result.Register(expr()));
			if (result.err) return result;
		}

		// 3. check for a semi-colon
		if (m_currentToken.type == Token::Type::SEMICOLON) {
			advance();

			u32 start = m_SyntaxTree.m_nodeIndices.size();
			u32 count = declarations.size();
			for (u64 i = 0; i < declarations.size(); i++) m_SyntaxTree.m_nodeIndices.push_back(declarations[i]);

			return result.Success(m_SyntaxTree.VarDeclareNode(start, count));
		}
		return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ';'" });
	}
	ParseResult Parser::if_stmt() {
		ParseResult result = {};
		advance();

		std::vector<u32> case_and_block;

		// get the "if" case and block pair
		case_and_block.push_back(result.Register(expr()));	// if-case
		if (result.err) return result;
		case_and_block.push_back(result.Register(stmt()));	// if-expression
		if (result.err) return result;

		// get the "else if" case and block pairs
		while (m_currentToken.matches(Token::Type::KEYWORD, "elif")) {
			advance();

			case_and_block.push_back(result.Register(expr()));	// elif-case
			if (result.err) return result;
			case_and_block.push_back(result.Register(stmt()));	// elif-expression
			if (result.err) return result;
		}

		// get the "else" block
		u32 _else_block = NodeNull;
		if (m_currentToken.matches(Token::Type::KEYWORD, "else")) {
			advance();

			_else_block = result.Register(stmt());
			if (result.err) return result;
		}

		u32 start = m_SyntaxTree.m_nodeIndices.size();
		u32 count = case_and_block.size();
		for (u64 i = 0; i < case_and_block.size(); i++) m_SyntaxTree.m_nodeIndices.push_back(case_and_block[i]);

		return result.Success(m_SyntaxTree.IfNode(start, count, _else_block));
	}
	ParseResult Parser::for_stmt() {
		ParseResult result = {};
		advance();

		if (m_currentToken.type != Token::Type::LPARENTH) return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected '(' after 'for'" });
		advance();

		// 1. initializer
		u32 init = NodeNull;
		if (m_currentToken.type == Token::Type::SEMICOLON) {
			init = m_SyntaxTree.NilNode();
			advance();
		}
		else if (m_currentToken.matches(Token::Type::KEYWORD, "let")) {
			init = result.Register(let_stmt());
			if (result.err) return result;
		}
		else if (m_currentToken.type != Token::Type::KEYWORD) {
			init = result.Register(expr_stmt());
			if (result.err) return result;
		}

		// 2. condition
		u32 condition = NodeNull;
		if (m_currentToken.type == Token::Type::SEMICOLON) {
			condition = m_SyntaxTree.BoolNode(true);
		}
		else {
			condition = result.Register(expr());
			if (result.err) return result;
		}

		if (m_currentToken.type != Token::Type::SEMICOLON) return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ';'" });
		advance();

		// 3. increment
		u32 increment = NodeNull;
		if (m_currentToken.type == Token::Type::RPARENTH) {
			increment = m_SyntaxTree.NilNode();
		}
		if (m_currentToken.type != Token::Type::RPARENTH) {
			increment = result.Register(expr());
			if (result.err) return result;
		}

		if (m_currentToken.type != Token::Type::RPARENTH) return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ')'" });
		advance();

		// 4. body
		u32 body = result.Register(stmt());
		if (result.err) return result;

		return result.Success(m_SyntaxTree.ForNode(init, condition, increment, body));
	}
	ParseResult Parser::while_stmt() {
		ParseResult result = {};
		advance();

		// get the condition and the body
		u32 condition = result.Register(expr());
		if (result.err) return result;
		u32 _block = result.Register(stmt());
		if (result.err) return result;

		// create while statement node
		return result.Success(m_SyntaxTree.WhileNode(condition, _block));
	}
	ParseResult Parser::return_stmt() {
		ParseResult result = {};
		advance();

		// 1. get the expression
		u32 _expr = 0;
		if (m_currentToken.type != Token::Type::SEMICOLON) {
			_expr = result.Register(expr());
			if (result.err) return result;
		}
		else {
			_expr = m_SyntaxTree.NilNode();
		}

		// 2. check for a semi-colon
		if (m_currentToken.type == Token::Type::SEMICOLON) {
			advance();
			return result.Success(m_SyntaxTree.ReturnNode(_expr));
		}
		return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ';'" });
	}
	ParseResult Parser::state_stmt() {
		ParseResult result = {};
		Token tok = m_currentToken;
		advance();

		// Note: I already know that the type of 'tok' is guaranteed to be a 'KEYWORD', now I just need to check the value.
		u32 stateNode = NodeNull;
		if (tok.value == "break") stateNode = m_SyntaxTree.BreakNode();
		else if (tok.value == "continue") stateNode = m_SyntaxTree.ContinueNode();
		else return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Unexpected keyword!" });

		if (m_currentToken.type == Token::Type::SEMICOLON) {
			advance();
			return result.Success(stateNode);
		}
		return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected ';'" });
	}
	ParseResult Parser::block() {
		ParseResult result = {};
		advance();

		std::vector<u32> statements;

		// 1. collect statements within '{' and '}'
		while (m_currentToken.type != Token::Type::RCURL) {
			statements.push_back(result.Register(stmt()));
			if (result.err) return result;
		}

		// 2. make block
		if (m_currentToken.type == Token::Type::RCURL) {
			advance();

			u32 start = m_SyntaxTree.m_nodeIndices.size();
			u32 count = statements.size();
			for (u64 i = 0; i < statements.size(); i++) m_SyntaxTree.m_nodeIndices.push_back(statements[i]);

			return result.Success(m_SyntaxTree.BlockNode(start, count));
		}
		return result.Failure({ m_currentToken.position.copy(), Err::Type::InvalidSyntaxErr, "Expected '}'" });
	}

#pragma endregion StatementParser

} // cg