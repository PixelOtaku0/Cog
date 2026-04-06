#include <parser.hpp>
#include <utils.hpp>

namespace cg {

	// Node
	str Node::ToString() {
		return "";
	}


	// SyntaxTree
	u32 SyntaxTree::NilNode() {
		Node node = {};
		node.type = Node::Type::NilNode;
		node.position = Position(-1, -1, -1, 1);

		u32 index = m_nodes.size();
		m_nodes.push_back(node);
		return index;
	}
	u32 SyntaxTree::NumNode(Token tok) {
		Node::Literal literal = { tok };

		Node node = {};
		node.type = Node::Type::NumNode;
		node.position = tok.position;
		node.data = literal;

		u32 index = m_nodes.size();
		m_nodes.push_back(node);
		return index;
	}
	u32 SyntaxTree::StrNode(Token tok) {
		Node::Literal literal = { tok };

		Node node = {};
		node.type = Node::Type::StrNode;
		node.position = tok.position;
		node.data = literal;

		u32 index = m_nodes.size();
		m_nodes.push_back(node);
		return index;
	}
	u32 SyntaxTree::UnaryOpNode(Token op, u32 operand) {
		Node::UnaryOp unaryOp = { op, operand };

		Node node = {};
		node.type = Node::Type::UnaryOpNode;
		node.position = op.position;		// TODO!!!
		node.data = unaryOp;

		u32 index = m_nodes.size();
		m_nodes.push_back(node);
		return index;
	}
	u32 SyntaxTree::BinOpNode(Token op, u32 left_operand, u32 right_operand) {
		Node::BinaryOp binOp = { op, left_operand, right_operand };

		Node node = {};
		node.type = Node::Type::BinOpNode;
		node.position = op.position;		// TODO!!!
		node.data = binOp;

		u32 index = m_nodes.size();
		m_nodes.push_back(node);
		return index;
	}
	u32 SyntaxTree::CallNode(Token callee, u32 start, u32 count) {
		Node::Call call = { callee, start, count };

		Node node = {};
		node.type = Node::Type::CallNode;
		node.position = callee.position;		// TODO!!!
		node.data = call;

		u32 index = m_nodes.size();
		m_nodes.push_back(node);
		return index;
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

		ParseResult result = expr();
		if (result.err) {
			std::cout << result.err.ToString() << std::endl;
		}

		std::cout << "syntax tree nodes:\n";
		for (auto& n : m_SyntaxTree.m_nodes) {
			std::cout << (i32)n.type << std::endl;
		}

		return {};
	}

	void Parser::advance() {
		if (m_tokenIndex < static_cast<i64>(m_tokenArray.size())) m_tokenIndex += 1;

		std::cout << "[" << cg::Token::TypeToStr(m_tokenArray[m_tokenIndex].type) << "]: ";

		switch (m_tokenArray[m_tokenIndex].type) {
		case cg::Token::Type::INT: std::cout << "\033[1;36m"; break;
		case cg::Token::Type::FLOAT: std::cout << "\033[1;32m"; break;
		case cg::Token::Type::STRING: std::cout << "\033[1;33m"; break;
		case cg::Token::Type::KEYWORD: std::cout << "\033[1;35m"; break;
		default: break;
		}
		std::cout << m_tokenArray[m_tokenIndex].value << "\033[0m" << std::endl;
		
		m_currentToken = m_tokenArray[m_tokenIndex];
	}

	u32 Parser::lbp(Token tok) {
		u32 result = 0;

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
		return result;
	}
	ParseResult Parser::nud(Token tok) {
		ParseResult result = {};

		if (tok.type == Token::Type::INT || tok.type == Token::Type::FLOAT) {
			return result.Success(m_SyntaxTree.NumNode(tok));
		}
		else if (tok.type == Token::Type::STRING) {
			return result.Success(m_SyntaxTree.StrNode(tok));
		}
		else if (contains(tok.type, { Token::Type::PLUS, Token::Type::MINUS, Token::Type::NOT })) {
			u32 operand = result.Register(expr());
			if (result.err) return result;
			return result.Success(m_SyntaxTree.UnaryOpNode(tok, operand));
		}

		// Make error
		return result.Failure({ tok.position.copy(), Err::Type::InvalidSyntaxErr, "Expected INT, FLOAT, STRING, IDENTIFIER, '+', '-', '(', or '['" });
	}
	ParseResult Parser::led(Token tok, u32 lhs) {
		ParseResult result = {};

		if (contains(tok.type, { Token::Type::PLUS, Token::Type::MINUS, Token::Type::MUL, Token::Type::DIV })) {
			u32 rhs = result.Register(expr(lbp(tok)));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.BinOpNode(tok, lhs, rhs));
		}
		else if (tok.type == Token::Type::POW) {
			u32 rhs = result.Register(expr(lbp(tok) - 1));
			if (result.err) return result;
			return result.Success(m_SyntaxTree.BinOpNode(tok, lhs, rhs));
		}
		
		return result.Success(lhs);
	}

} // cg