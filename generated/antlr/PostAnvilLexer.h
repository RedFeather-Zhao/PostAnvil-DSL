
// Generated from grammar/PostAnvil.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  PostAnvilLexer : public antlr4::Lexer {
public:
  enum {
    T__0 = 1, RULE = 2, FILTER = 3, ATTR = 4, FUNC = 5, SORT = 6, SELECT = 7,
    KW_BY = 8, KW_WRITE = 9, KW_RESCORE = 10, KW_FUSE = 11, KW_REPLACE = 12,
    KW_CONNECT = 13, KW_REDUCE = 14, KW_EMIT = 15, KW_REMEMBER = 16, KW_FIELDS = 17,
    KW_HISTORY = 18, KW_STATE = 19, KW_NEXT = 20, GROUP = 21, APPEND = 22,
    FROM = 23, IMPORT = 24, EXPORT = 25, AS = 26, AND = 27, OR = 28, NOT = 29,
    BOOL_LIT = 30, SELF = 31, NUM = 32, STR = 33, BOOL = 34, INST = 35,
    ANY = 36, ALL_INST = 37, RETURN = 38, BREAK = 39, CONTINUE = 40, IF = 41,
    ELIF = 42, ELSE = 43, FOR = 44, IN = 45, ASC = 46, DESC = 47, LCURLY = 48,
    RCURLY = 49, ARROW = 50, PLUS = 51, MINUS = 52, STAR = 53, SLASH = 54,
    LT = 55, GT = 56, LE = 57, GE = 58, EQ = 59, NE = 60, DOT = 61, LPAREN = 62,
    RPAREN = 63, COMMA = 64, ASSIGN = 65, AT = 66, NUMBER = 67, STRING = 68,
    IDENTIFIER = 69, WS = 70, LINE_CONTINUATION = 71, NEWLINE = 72, COMMENT = 73
  };

  explicit PostAnvilLexer(antlr4::CharStream *input);

  ~PostAnvilLexer() override;


  std::string getGrammarFileName() const override;

  const std::vector<std::string>& getRuleNames() const override;

  const std::vector<std::string>& getChannelNames() const override;

  const std::vector<std::string>& getModeNames() const override;

  const antlr4::dfa::Vocabulary& getVocabulary() const override;

  antlr4::atn::SerializedATNView getSerializedATN() const override;

  const antlr4::atn::ATN& getATN() const override;

  // By default the static state used to implement the lexer is lazily initialized during the first
  // call to the constructor. You can call this function if you wish to initialize the static state
  // ahead of time.
  static void initialize();

private:

  // Individual action functions triggered by action() above.

  // Individual semantic predicate functions triggered by sempred() above.

};

