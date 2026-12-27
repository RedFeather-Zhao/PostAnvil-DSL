
// Generated from grammar/PostAnvil.g4 by ANTLR 4.13.2

#pragma once


#include "antlr4-runtime.h"




class  PostAnvilLexer : public antlr4::Lexer {
public:
  enum {
    T__0 = 1, RULE = 2, FILTER = 3, ATTR = 4, FUNC = 5, SORT = 6, SELECT = 7,
    GROUP = 8, APPEND = 9, FROM = 10, IMPORT = 11, EXPORT = 12, AS = 13,
    AND = 14, OR = 15, NOT = 16, BOOL_LIT = 17, SELF = 18, NUM = 19, STR = 20,
    BOOL = 21, INST = 22, ANY = 23, ALL_INST = 24, RETURN = 25, BREAK = 26,
    CONTINUE = 27, IF = 28, ELIF = 29, ELSE = 30, FOR = 31, IN = 32, ASC = 33,
    DESC = 34, LCURLY = 35, RCURLY = 36, ARROW = 37, PLUS = 38, MINUS = 39,
    STAR = 40, SLASH = 41, LT = 42, GT = 43, LE = 44, GE = 45, EQ = 46,
    NE = 47, DOT = 48, LPAREN = 49, RPAREN = 50, COMMA = 51, ASSIGN = 52,
    AT = 53, NUMBER = 54, STRING = 55, IDENTIFIER = 56, WS = 57, LINE_CONTINUATION = 58,
    NEWLINE = 59, COMMENT = 60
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

