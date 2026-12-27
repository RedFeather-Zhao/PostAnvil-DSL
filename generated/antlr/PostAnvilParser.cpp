
// Generated from grammar/PostAnvil.g4 by ANTLR 4.13.2


#include "PostAnvilListener.h"
#include "PostAnvilVisitor.h"

#include "PostAnvilParser.h"


using namespace antlrcpp;

using namespace antlr4;

namespace {

struct PostAnvilParserStaticData final {
  PostAnvilParserStaticData(std::vector<std::string> ruleNames,
                        std::vector<std::string> literalNames,
                        std::vector<std::string> symbolicNames)
      : ruleNames(std::move(ruleNames)), literalNames(std::move(literalNames)),
        symbolicNames(std::move(symbolicNames)),
        vocabulary(this->literalNames, this->symbolicNames) {}

  PostAnvilParserStaticData(const PostAnvilParserStaticData&) = delete;
  PostAnvilParserStaticData(PostAnvilParserStaticData&&) = delete;
  PostAnvilParserStaticData& operator=(const PostAnvilParserStaticData&) = delete;
  PostAnvilParserStaticData& operator=(PostAnvilParserStaticData&&) = delete;

  std::vector<antlr4::dfa::DFA> decisionToDFA;
  antlr4::atn::PredictionContextCache sharedContextCache;
  const std::vector<std::string> ruleNames;
  const std::vector<std::string> literalNames;
  const std::vector<std::string> symbolicNames;
  const antlr4::dfa::Vocabulary vocabulary;
  antlr4::atn::SerializedATNView serializedATN;
  std::unique_ptr<antlr4::atn::ATN> atn;
};

::antlr4::internal::OnceFlag postanvilParserOnceFlag;
#if ANTLR4_USE_THREAD_LOCAL_CACHE
static thread_local
#endif
std::unique_ptr<PostAnvilParserStaticData> postanvilParserStaticData = nullptr;

void postanvilParserInitialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  if (postanvilParserStaticData != nullptr) {
    return;
  }
#else
  assert(postanvilParserStaticData == nullptr);
#endif
  auto staticData = std::make_unique<PostAnvilParserStaticData>(
    std::vector<std::string>{
      "program", "newlines", "declaration", "rememberDef", "projection",
      "stateDef", "nextDef", "importDef", "importItem", "exportDef", "exportItem",
      "globalDef", "type", "condition_block", "attr_block", "sort_block",
      "stmt_block", "rule_", "filter_rule", "attr_rule", "group_rule", "append_rule",
      "sort_rule", "select_rule", "fuse_rule", "emit_box", "func_rule",
      "attr_def", "attr_lvalue", "typed_params", "typed_param", "statement",
      "ifStmt", "ifBranch", "elifBranch", "elseBranch", "forStmt", "sort_key",
      "direction", "class_expr", "class_selector", "class_group", "for_source",
      "bool_expr", "expr", "or_expr", "and_expr", "not_expr", "cmp_expr",
      "add_expr", "mul_expr", "unary_expr", "primary", "func_call", "attribute",
      "comp_op", "add_op", "mul_op"
    },
    std::vector<std::string>{
      "", "':'", "'RULE'", "'FILTER'", "'ATTR'", "'FUNC'", "'SORT'", "'SELECT'",
      "'BY'", "'WRITE'", "'RESCORE'", "'FUSE'", "'REPLACE'", "'CONNECT'",
      "'REDUCE'", "'EMIT'", "'REMEMBER'", "'FIELDS'", "'HISTORY'", "'STATE'",
      "'NEXT'", "'GROUP'", "'APPEND'", "'FROM'", "'IMPORT'", "'EXPORT'",
      "'AS'", "'AND'", "'OR'", "'NOT'", "", "'SELF'", "'NUM'", "'STR'",
      "'BOOL'", "'INST'", "'ANY'", "'ALL_INST'", "'RETURN'", "'BREAK'",
      "'CONTINUE'", "'IF'", "'ELIF'", "'ELSE'", "'FOR'", "'IN'", "'ASC'",
      "'DESC'", "'{'", "'}'", "'->'", "'+'", "'-'", "'*'", "'/'", "'<'",
      "'>'", "'<='", "'>='", "'=='", "'!='", "'.'", "'('", "')'", "','",
      "'='", "'@'"
    },
    std::vector<std::string>{
      "", "", "RULE", "FILTER", "ATTR", "FUNC", "SORT", "SELECT", "KW_BY",
      "KW_WRITE", "KW_RESCORE", "KW_FUSE", "KW_REPLACE", "KW_CONNECT", "KW_REDUCE",
      "KW_EMIT", "KW_REMEMBER", "KW_FIELDS", "KW_HISTORY", "KW_STATE", "KW_NEXT",
      "GROUP", "APPEND", "FROM", "IMPORT", "EXPORT", "AS", "AND", "OR",
      "NOT", "BOOL_LIT", "SELF", "NUM", "STR", "BOOL", "INST", "ANY", "ALL_INST",
      "RETURN", "BREAK", "CONTINUE", "IF", "ELIF", "ELSE", "FOR", "IN",
      "ASC", "DESC", "LCURLY", "RCURLY", "ARROW", "PLUS", "MINUS", "STAR",
      "SLASH", "LT", "GT", "LE", "GE", "EQ", "NE", "DOT", "LPAREN", "RPAREN",
      "COMMA", "ASSIGN", "AT", "NUMBER", "STRING", "IDENTIFIER", "WS", "LINE_CONTINUATION",
      "NEWLINE", "COMMENT"
    }
  );
  static const int32_t serializedATNSegment[] = {
    4,1,73,705,2,0,7,0,2,1,7,1,2,2,7,2,2,3,7,3,2,4,7,4,2,5,7,5,2,6,7,6,2,
  	7,7,7,2,8,7,8,2,9,7,9,2,10,7,10,2,11,7,11,2,12,7,12,2,13,7,13,2,14,7,
  	14,2,15,7,15,2,16,7,16,2,17,7,17,2,18,7,18,2,19,7,19,2,20,7,20,2,21,7,
  	21,2,22,7,22,2,23,7,23,2,24,7,24,2,25,7,25,2,26,7,26,2,27,7,27,2,28,7,
  	28,2,29,7,29,2,30,7,30,2,31,7,31,2,32,7,32,2,33,7,33,2,34,7,34,2,35,7,
  	35,2,36,7,36,2,37,7,37,2,38,7,38,2,39,7,39,2,40,7,40,2,41,7,41,2,42,7,
  	42,2,43,7,43,2,44,7,44,2,45,7,45,2,46,7,46,2,47,7,47,2,48,7,48,2,49,7,
    49,2,50,7,50,2,51,7,51,2,52,7,52,2,53,7,53,2,54,7,54,2,55,7,55,2,56,7,
    56,2,57,7,57,1,0,5,0,118,8,0,10,0,12,0,121,9,0,1,0,1,0,3,0,125,8,0,1,
    0,4,0,128,8,0,11,0,12,0,129,5,0,132,8,0,10,0,12,0,135,9,0,1,0,1,0,3,0,
    139,8,0,1,0,1,0,1,1,4,1,144,8,1,11,1,12,1,145,1,2,1,2,1,2,1,2,1,2,1,2,
    3,2,154,8,2,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,1,3,5,3,167,8,3,10,
    3,12,3,170,9,3,1,3,1,3,1,4,1,4,1,4,3,4,177,8,4,1,5,1,5,1,5,1,5,1,5,3,
    5,184,8,5,1,5,1,5,1,5,3,5,189,8,5,1,6,1,6,1,6,1,6,1,6,1,7,1,7,1,7,1,7,
    5,7,200,8,7,10,7,12,7,203,9,7,1,8,1,8,1,8,1,8,3,8,209,8,8,1,9,1,9,1,9,
    1,9,5,9,215,8,9,10,9,12,9,218,9,9,1,10,1,10,1,10,1,10,1,11,1,11,1,11,
    1,11,1,11,1,11,1,11,1,11,3,11,232,8,11,1,12,1,12,1,13,1,13,3,13,238,8,
    13,1,13,1,13,1,13,1,13,5,13,244,8,13,10,13,12,13,247,9,13,1,13,3,13,250,
    8,13,3,13,252,8,13,1,13,1,13,1,14,1,14,3,14,258,8,14,1,14,1,14,1,14,1,
    14,5,14,264,8,14,10,14,12,14,267,9,14,1,14,3,14,270,8,14,3,14,272,8,14,
    1,14,1,14,1,15,1,15,3,15,278,8,15,1,15,1,15,1,15,1,15,5,15,284,8,15,10,
    15,12,15,287,9,15,1,15,3,15,290,8,15,1,15,1,15,1,16,1,16,3,16,296,8,16,
    1,16,1,16,1,16,1,16,5,16,302,8,16,10,16,12,16,305,9,16,1,16,3,16,308,
    8,16,3,16,310,8,16,1,16,1,16,1,17,1,17,1,17,1,17,1,17,1,17,1,17,1,17,
    3,17,322,8,17,1,18,1,18,1,18,1,18,3,18,328,8,18,1,18,1,18,1,19,1,19,1,
    19,1,19,3,19,336,8,19,1,19,1,19,1,20,1,20,1,20,1,20,1,20,1,20,3,20,346,
    8,20,1,20,1,20,1,21,1,21,1,21,1,21,1,21,1,21,3,21,356,8,21,1,21,1,21,
    1,22,1,22,1,22,1,22,3,22,364,8,22,1,22,1,22,1,23,1,23,1,23,1,23,1,23,
    1,23,1,23,1,23,1,23,1,23,3,23,378,8,23,3,23,380,8,23,1,23,3,23,383,8,
    23,1,23,1,23,1,24,1,24,1,24,1,24,1,24,1,24,3,24,393,8,24,1,24,3,24,396,
    8,24,1,24,1,24,3,24,400,8,24,1,24,1,24,1,24,1,24,1,24,1,24,1,24,3,24,
    409,8,24,1,24,1,24,3,24,413,8,24,1,24,1,24,3,24,417,8,24,1,24,1,24,3,
    24,421,8,24,1,24,1,24,1,25,1,25,1,25,1,25,3,25,429,8,25,1,25,1,25,1,25,
    3,25,434,8,25,1,25,5,25,437,8,25,10,25,12,25,440,9,25,1,25,3,25,443,8,
    25,1,25,1,25,1,25,3,25,448,8,25,1,26,1,26,1,26,1,26,1,26,3,26,455,8,26,
    1,26,1,26,1,26,3,26,460,8,26,1,26,3,26,463,8,26,1,26,1,26,1,27,1,27,1,
    27,1,27,1,28,1,28,1,28,1,28,1,28,1,28,3,28,477,8,28,1,29,1,29,1,29,5,
    29,482,8,29,10,29,12,29,485,9,29,1,30,1,30,1,30,1,30,1,31,1,31,1,31,1,
    31,1,31,1,31,1,31,1,31,1,31,1,31,1,31,1,31,1,31,1,31,1,31,1,31,1,31,1,
    31,1,31,3,31,510,8,31,1,32,1,32,3,32,514,8,32,1,32,5,32,517,8,32,10,32,
    12,32,520,9,32,1,32,3,32,523,8,32,1,32,3,32,526,8,32,1,33,1,33,1,33,3,
    33,531,8,33,1,33,1,33,1,34,1,34,1,34,3,34,538,8,34,1,34,1,34,1,35,1,35,
    3,35,544,8,35,1,35,1,35,1,36,1,36,1,36,1,36,1,36,3,36,553,8,36,1,36,1,
    36,1,37,1,37,1,37,1,38,1,38,1,39,1,39,1,40,1,40,1,40,5,40,567,8,40,10,
    40,12,40,570,9,40,1,40,3,40,573,8,40,1,41,1,41,1,41,1,42,1,42,1,42,1,
    42,1,42,1,42,1,42,1,42,1,42,3,42,587,8,42,1,43,1,43,1,44,1,44,1,45,1,
    45,1,45,5,45,596,8,45,10,45,12,45,599,9,45,1,46,1,46,1,46,5,46,604,8,
    46,10,46,12,46,607,9,46,1,47,1,47,1,47,3,47,612,8,47,1,48,1,48,1,48,1,
    48,3,48,618,8,48,1,49,1,49,1,49,1,49,5,49,624,8,49,10,49,12,49,627,9,
    49,1,50,1,50,1,50,1,50,5,50,633,8,50,10,50,12,50,636,9,50,1,51,1,51,1,
    51,3,51,641,8,51,1,52,1,52,1,52,1,52,1,52,1,52,1,52,1,52,1,52,1,52,1,
    52,3,52,654,8,52,1,53,1,53,1,53,1,53,1,53,5,53,661,8,53,10,53,12,53,664,
    9,53,3,53,666,8,53,1,53,1,53,1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,
    1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,1,54,
    1,54,1,54,1,54,1,54,1,54,3,54,697,8,54,1,55,1,55,1,56,1,56,1,57,1,57,
    1,57,0,0,58,0,2,4,6,8,10,12,14,16,18,20,22,24,26,28,30,32,34,36,38,40,
    42,44,46,48,50,52,54,56,58,60,62,64,66,68,70,72,74,76,78,80,82,84,86,
    88,90,92,94,96,98,100,102,104,106,108,110,112,114,0,7,1,0,32,36,1,0,39,
    40,1,0,46,47,2,0,37,37,68,69,1,0,55,60,1,0,51,52,1,0,53,54,756,0,119,
    1,0,0,0,2,143,1,0,0,0,4,153,1,0,0,0,6,155,1,0,0,0,8,173,1,0,0,0,10,178,
    1,0,0,0,12,190,1,0,0,0,14,195,1,0,0,0,16,204,1,0,0,0,18,210,1,0,0,0,20,
    219,1,0,0,0,22,231,1,0,0,0,24,233,1,0,0,0,26,235,1,0,0,0,28,255,1,0,0,
    0,30,275,1,0,0,0,32,293,1,0,0,0,34,321,1,0,0,0,36,323,1,0,0,0,38,331,
    1,0,0,0,40,339,1,0,0,0,42,349,1,0,0,0,44,359,1,0,0,0,46,367,1,0,0,0,48,
    386,1,0,0,0,50,424,1,0,0,0,52,449,1,0,0,0,54,466,1,0,0,0,56,476,1,0,0,
    0,58,478,1,0,0,0,60,486,1,0,0,0,62,509,1,0,0,0,64,511,1,0,0,0,66,527,
    1,0,0,0,68,534,1,0,0,0,70,541,1,0,0,0,72,547,1,0,0,0,74,556,1,0,0,0,76,
    559,1,0,0,0,78,561,1,0,0,0,80,572,1,0,0,0,82,574,1,0,0,0,84,586,1,0,0,
    0,86,588,1,0,0,0,88,590,1,0,0,0,90,592,1,0,0,0,92,600,1,0,0,0,94,611,
    1,0,0,0,96,613,1,0,0,0,98,619,1,0,0,0,100,628,1,0,0,0,102,640,1,0,0,0,
    104,653,1,0,0,0,106,655,1,0,0,0,108,696,1,0,0,0,110,698,1,0,0,0,112,700,
    1,0,0,0,114,702,1,0,0,0,116,118,3,2,1,0,117,116,1,0,0,0,118,121,1,0,0,
    0,119,117,1,0,0,0,119,120,1,0,0,0,120,133,1,0,0,0,121,119,1,0,0,0,122,
    125,3,4,2,0,123,125,3,34,17,0,124,122,1,0,0,0,124,123,1,0,0,0,125,127,
    1,0,0,0,126,128,3,2,1,0,127,126,1,0,0,0,128,129,1,0,0,0,129,127,1,0,0,
    0,129,130,1,0,0,0,130,132,1,0,0,0,131,124,1,0,0,0,132,135,1,0,0,0,133,
    131,1,0,0,0,133,134,1,0,0,0,134,138,1,0,0,0,135,133,1,0,0,0,136,139,3,
    4,2,0,137,139,3,34,17,0,138,136,1,0,0,0,138,137,1,0,0,0,138,139,1,0,0,
    0,139,140,1,0,0,0,140,141,5,0,0,1,141,1,1,0,0,0,142,144,5,72,0,0,143,
    142,1,0,0,0,144,145,1,0,0,0,145,143,1,0,0,0,145,146,1,0,0,0,146,3,1,0,
    0,0,147,154,3,14,7,0,148,154,3,18,9,0,149,154,3,22,11,0,150,154,3,6,3,
    0,151,154,3,10,5,0,152,154,3,12,6,0,153,147,1,0,0,0,153,148,1,0,0,0,153,
    149,1,0,0,0,153,150,1,0,0,0,153,151,1,0,0,0,153,152,1,0,0,0,154,5,1,0,
    0,0,155,156,5,16,0,0,156,157,5,69,0,0,157,158,5,23,0,0,158,159,3,78,39,
    0,159,160,5,69,0,0,160,161,5,67,0,0,161,162,5,17,0,0,162,163,5,62,0,0,
    163,168,3,8,4,0,164,165,5,64,0,0,165,167,3,8,4,0,166,164,1,0,0,0,167,
    170,1,0,0,0,168,166,1,0,0,0,168,169,1,0,0,0,169,171,1,0,0,0,170,168,1,
    0,0,0,171,172,5,63,0,0,172,7,1,0,0,0,173,176,5,69,0,0,174,175,5,1,0,0,
    175,177,3,24,12,0,176,174,1,0,0,0,176,177,1,0,0,0,177,9,1,0,0,0,178,179,
    5,19,0,0,179,180,3,24,12,0,180,181,5,69,0,0,181,188,5,65,0,0,182,184,
    5,52,0,0,183,182,1,0,0,0,183,184,1,0,0,0,184,185,1,0,0,0,185,189,5,67,
    0,0,186,189,5,68,0,0,187,189,5,30,0,0,188,183,1,0,0,0,188,186,1,0,0,0,
    188,187,1,0,0,0,189,11,1,0,0,0,190,191,5,20,0,0,191,192,5,69,0,0,192,
    193,5,65,0,0,193,194,3,88,44,0,194,13,1,0,0,0,195,196,5,24,0,0,196,201,
    3,16,8,0,197,198,5,64,0,0,198,200,3,16,8,0,199,197,1,0,0,0,200,203,1,
    0,0,0,201,199,1,0,0,0,201,202,1,0,0,0,202,15,1,0,0,0,203,201,1,0,0,0,
    204,205,3,24,12,0,205,208,5,69,0,0,206,207,5,26,0,0,207,209,5,69,0,0,
    208,206,1,0,0,0,208,209,1,0,0,0,209,17,1,0,0,0,210,211,5,25,0,0,211,216,
    3,20,10,0,212,213,5,64,0,0,213,215,3,20,10,0,214,212,1,0,0,0,215,218,
    1,0,0,0,216,214,1,0,0,0,216,217,1,0,0,0,217,19,1,0,0,0,218,216,1,0,0,
    0,219,220,3,88,44,0,220,221,5,26,0,0,221,222,5,69,0,0,222,21,1,0,0,0,
    223,224,3,24,12,0,224,225,5,69,0,0,225,226,5,65,0,0,226,227,3,88,44,0,
    227,232,1,0,0,0,228,229,5,69,0,0,229,230,5,65,0,0,230,232,3,88,44,0,231,
    223,1,0,0,0,231,228,1,0,0,0,232,23,1,0,0,0,233,234,7,0,0,0,234,25,1,0,
    0,0,235,237,5,48,0,0,236,238,3,2,1,0,237,236,1,0,0,0,237,238,1,0,0,0,
    238,251,1,0,0,0,239,245,3,86,43,0,240,241,3,2,1,0,241,242,3,86,43,0,242,
    244,1,0,0,0,243,240,1,0,0,0,244,247,1,0,0,0,245,243,1,0,0,0,245,246,1,
    0,0,0,246,249,1,0,0,0,247,245,1,0,0,0,248,250,3,2,1,0,249,248,1,0,0,0,
    249,250,1,0,0,0,250,252,1,0,0,0,251,239,1,0,0,0,251,252,1,0,0,0,252,253,
    1,0,0,0,253,254,5,49,0,0,254,27,1,0,0,0,255,257,5,48,0,0,256,258,3,2,
    1,0,257,256,1,0,0,0,257,258,1,0,0,0,258,271,1,0,0,0,259,265,3,54,27,0,
    260,261,3,2,1,0,261,262,3,54,27,0,262,264,1,0,0,0,263,260,1,0,0,0,264,
    267,1,0,0,0,265,263,1,0,0,0,265,266,1,0,0,0,266,269,1,0,0,0,267,265,1,
    0,0,0,268,270,3,2,1,0,269,268,1,0,0,0,269,270,1,0,0,0,270,272,1,0,0,0,
    271,259,1,0,0,0,271,272,1,0,0,0,272,273,1,0,0,0,273,274,5,49,0,0,274,
    29,1,0,0,0,275,277,5,48,0,0,276,278,3,2,1,0,277,276,1,0,0,0,277,278,1,
    0,0,0,278,279,1,0,0,0,279,285,3,74,37,0,280,281,3,2,1,0,281,282,3,74,
    37,0,282,284,1,0,0,0,283,280,1,0,0,0,284,287,1,0,0,0,285,283,1,0,0,0,
    285,286,1,0,0,0,286,289,1,0,0,0,287,285,1,0,0,0,288,290,3,2,1,0,289,288,
    1,0,0,0,289,290,1,0,0,0,290,291,1,0,0,0,291,292,5,49,0,0,292,31,1,0,0,
    0,293,295,5,48,0,0,294,296,3,2,1,0,295,294,1,0,0,0,295,296,1,0,0,0,296,
    309,1,0,0,0,297,303,3,62,31,0,298,299,3,2,1,0,299,300,3,62,31,0,300,302,
    1,0,0,0,301,298,1,0,0,0,302,305,1,0,0,0,303,301,1,0,0,0,303,304,1,0,0,
    0,304,307,1,0,0,0,305,303,1,0,0,0,306,308,3,2,1,0,307,306,1,0,0,0,307,
    308,1,0,0,0,308,310,1,0,0,0,309,297,1,0,0,0,309,310,1,0,0,0,310,311,1,
    0,0,0,311,312,5,49,0,0,312,33,1,0,0,0,313,322,3,36,18,0,314,322,3,38,
    19,0,315,322,3,40,20,0,316,322,3,42,21,0,317,322,3,44,22,0,318,322,3,
    46,23,0,319,322,3,48,24,0,320,322,3,52,26,0,321,313,1,0,0,0,321,314,1,
    0,0,0,321,315,1,0,0,0,321,316,1,0,0,0,321,317,1,0,0,0,321,318,1,0,0,0,
    321,319,1,0,0,0,321,320,1,0,0,0,322,35,1,0,0,0,323,324,5,2,0,0,324,325,
    5,3,0,0,325,327,3,80,40,0,326,328,3,2,1,0,327,326,1,0,0,0,327,328,1,0,
    0,0,328,329,1,0,0,0,329,330,3,26,13,0,330,37,1,0,0,0,331,332,5,2,0,0,
    332,333,5,4,0,0,333,335,3,80,40,0,334,336,3,2,1,0,335,334,1,0,0,0,335,
    336,1,0,0,0,336,337,1,0,0,0,337,338,3,28,14,0,338,39,1,0,0,0,339,340,
    5,2,0,0,340,341,5,21,0,0,341,342,3,78,39,0,342,343,5,23,0,0,343,345,3,
    80,40,0,344,346,3,2,1,0,345,344,1,0,0,0,345,346,1,0,0,0,346,347,1,0,0,
    0,347,348,3,26,13,0,348,41,1,0,0,0,349,350,5,2,0,0,350,351,5,22,0,0,351,
    352,3,78,39,0,352,353,5,23,0,0,353,355,3,80,40,0,354,356,3,2,1,0,355,
    354,1,0,0,0,355,356,1,0,0,0,356,357,1,0,0,0,357,358,3,26,13,0,358,43,
    1,0,0,0,359,360,5,2,0,0,360,361,5,6,0,0,361,363,3,80,40,0,362,364,3,2,
    1,0,363,362,1,0,0,0,363,364,1,0,0,0,364,365,1,0,0,0,365,366,3,30,15,0,
    366,45,1,0,0,0,367,368,5,2,0,0,368,369,5,7,0,0,369,370,3,80,40,0,370,
    371,5,26,0,0,371,379,5,69,0,0,372,373,5,8,0,0,373,374,3,88,44,0,374,377,
    3,76,38,0,375,376,5,9,0,0,376,378,5,69,0,0,377,375,1,0,0,0,377,378,1,
    0,0,0,378,380,1,0,0,0,379,372,1,0,0,0,379,380,1,0,0,0,380,382,1,0,0,0,
    381,383,3,2,1,0,382,381,1,0,0,0,382,383,1,0,0,0,383,384,1,0,0,0,384,385,
    3,32,16,0,385,47,1,0,0,0,386,387,5,2,0,0,387,388,5,11,0,0,388,392,3,78,
    39,0,389,393,5,12,0,0,390,391,5,22,0,0,391,393,3,78,39,0,392,389,1,0,
    0,0,392,390,1,0,0,0,393,395,1,0,0,0,394,396,3,2,1,0,395,394,1,0,0,0,395,
    396,1,0,0,0,396,397,1,0,0,0,397,399,5,48,0,0,398,400,3,2,1,0,399,398,
    1,0,0,0,399,400,1,0,0,0,400,401,1,0,0,0,401,402,5,13,0,0,402,403,5,62,
    0,0,403,404,5,69,0,0,404,405,5,64,0,0,405,406,5,69,0,0,406,408,5,63,0,
    0,407,409,3,2,1,0,408,407,1,0,0,0,408,409,1,0,0,0,409,410,1,0,0,0,410,
    412,3,32,16,0,411,413,3,2,1,0,412,411,1,0,0,0,412,413,1,0,0,0,413,414,
    1,0,0,0,414,416,5,14,0,0,415,417,3,2,1,0,416,415,1,0,0,0,416,417,1,0,
    0,0,417,418,1,0,0,0,418,420,3,32,16,0,419,421,3,2,1,0,420,419,1,0,0,0,
    420,421,1,0,0,0,421,422,1,0,0,0,422,423,5,49,0,0,423,49,1,0,0,0,424,425,
    5,15,0,0,425,426,5,69,0,0,426,428,5,62,0,0,427,429,3,2,1,0,428,427,1,
    0,0,0,428,429,1,0,0,0,429,430,1,0,0,0,430,438,3,88,44,0,431,433,5,64,
    0,0,432,434,3,2,1,0,433,432,1,0,0,0,433,434,1,0,0,0,434,435,1,0,0,0,435,
    437,3,88,44,0,436,431,1,0,0,0,437,440,1,0,0,0,438,436,1,0,0,0,438,439,
    1,0,0,0,439,442,1,0,0,0,440,438,1,0,0,0,441,443,3,2,1,0,442,441,1,0,0,
    0,442,443,1,0,0,0,443,444,1,0,0,0,444,447,5,63,0,0,445,446,5,69,0,0,446,
    448,5,69,0,0,447,445,1,0,0,0,447,448,1,0,0,0,448,51,1,0,0,0,449,450,5,
    2,0,0,450,451,5,5,0,0,451,452,5,69,0,0,452,454,5,62,0,0,453,455,3,58,
    29,0,454,453,1,0,0,0,454,455,1,0,0,0,455,456,1,0,0,0,456,459,5,63,0,0,
    457,458,5,50,0,0,458,460,3,24,12,0,459,457,1,0,0,0,459,460,1,0,0,0,460,
    462,1,0,0,0,461,463,3,2,1,0,462,461,1,0,0,0,462,463,1,0,0,0,463,464,1,
    0,0,0,464,465,3,32,16,0,465,53,1,0,0,0,466,467,3,56,28,0,467,468,5,65,
    0,0,468,469,3,88,44,0,469,55,1,0,0,0,470,471,5,31,0,0,471,472,5,61,0,
    0,472,477,5,69,0,0,473,474,5,68,0,0,474,475,5,61,0,0,475,477,5,69,0,0,
    476,470,1,0,0,0,476,473,1,0,0,0,477,57,1,0,0,0,478,483,3,60,30,0,479,
    480,5,64,0,0,480,482,3,60,30,0,481,479,1,0,0,0,482,485,1,0,0,0,483,481,
    1,0,0,0,483,484,1,0,0,0,484,59,1,0,0,0,485,483,1,0,0,0,486,487,5,69,0,
    0,487,488,5,1,0,0,488,489,3,24,12,0,489,61,1,0,0,0,490,491,3,24,12,0,
    491,492,5,69,0,0,492,493,5,65,0,0,493,494,3,88,44,0,494,510,1,0,0,0,495,
    496,5,69,0,0,496,497,5,65,0,0,497,510,3,88,44,0,498,510,3,64,32,0,499,
    510,3,72,36,0,500,510,3,88,44,0,501,502,5,38,0,0,502,510,3,88,44,0,503,
    504,5,10,0,0,504,505,5,69,0,0,505,506,5,65,0,0,506,510,3,88,44,0,507,
    510,3,50,25,0,508,510,7,1,0,0,509,490,1,0,0,0,509,495,1,0,0,0,509,498,
    1,0,0,0,509,499,1,0,0,0,509,500,1,0,0,0,509,501,1,0,0,0,509,503,1,0,0,
    0,509,507,1,0,0,0,509,508,1,0,0,0,510,63,1,0,0,0,511,518,3,66,33,0,512,
    514,3,2,1,0,513,512,1,0,0,0,513,514,1,0,0,0,514,515,1,0,0,0,515,517,3,
    68,34,0,516,513,1,0,0,0,517,520,1,0,0,0,518,516,1,0,0,0,518,519,1,0,0,
    0,519,525,1,0,0,0,520,518,1,0,0,0,521,523,3,2,1,0,522,521,1,0,0,0,522,
    523,1,0,0,0,523,524,1,0,0,0,524,526,3,70,35,0,525,522,1,0,0,0,525,526,
    1,0,0,0,526,65,1,0,0,0,527,528,5,41,0,0,528,530,3,88,44,0,529,531,3,2,
    1,0,530,529,1,0,0,0,530,531,1,0,0,0,531,532,1,0,0,0,532,533,3,32,16,0,
    533,67,1,0,0,0,534,535,5,42,0,0,535,537,3,88,44,0,536,538,3,2,1,0,537,
    536,1,0,0,0,537,538,1,0,0,0,538,539,1,0,0,0,539,540,3,32,16,0,540,69,
    1,0,0,0,541,543,5,43,0,0,542,544,3,2,1,0,543,542,1,0,0,0,543,544,1,0,
    0,0,544,545,1,0,0,0,545,546,3,32,16,0,546,71,1,0,0,0,547,548,5,44,0,0,
    548,549,5,69,0,0,549,550,5,45,0,0,550,552,3,84,42,0,551,553,3,2,1,0,552,
    551,1,0,0,0,552,553,1,0,0,0,553,554,1,0,0,0,554,555,3,32,16,0,555,73,
    1,0,0,0,556,557,3,88,44,0,557,558,3,76,38,0,558,75,1,0,0,0,559,560,7,
    2,0,0,560,77,1,0,0,0,561,562,7,3,0,0,562,79,1,0,0,0,563,568,3,78,39,0,
    564,565,5,64,0,0,565,567,3,78,39,0,566,564,1,0,0,0,567,570,1,0,0,0,568,
    566,1,0,0,0,568,569,1,0,0,0,569,573,1,0,0,0,570,568,1,0,0,0,571,573,3,
    82,41,0,572,563,1,0,0,0,572,571,1,0,0,0,573,81,1,0,0,0,574,575,5,66,0,
    0,575,576,5,69,0,0,576,83,1,0,0,0,577,578,5,18,0,0,578,579,5,62,0,0,579,
    580,5,69,0,0,580,581,5,64,0,0,581,582,5,67,0,0,582,587,5,63,0,0,583,587,
    5,37,0,0,584,587,3,88,44,0,585,587,3,82,41,0,586,577,1,0,0,0,586,583,
    1,0,0,0,586,584,1,0,0,0,586,585,1,0,0,0,587,85,1,0,0,0,588,589,3,90,45,
    0,589,87,1,0,0,0,590,591,3,90,45,0,591,89,1,0,0,0,592,597,3,92,46,0,593,
    594,5,28,0,0,594,596,3,92,46,0,595,593,1,0,0,0,596,599,1,0,0,0,597,595,
    1,0,0,0,597,598,1,0,0,0,598,91,1,0,0,0,599,597,1,0,0,0,600,605,3,94,47,
    0,601,602,5,27,0,0,602,604,3,94,47,0,603,601,1,0,0,0,604,607,1,0,0,0,
    605,603,1,0,0,0,605,606,1,0,0,0,606,93,1,0,0,0,607,605,1,0,0,0,608,609,
    5,29,0,0,609,612,3,94,47,0,610,612,3,96,48,0,611,608,1,0,0,0,611,610,
    1,0,0,0,612,95,1,0,0,0,613,617,3,98,49,0,614,615,3,110,55,0,615,616,3,
    98,49,0,616,618,1,0,0,0,617,614,1,0,0,0,617,618,1,0,0,0,618,97,1,0,0,
    0,619,625,3,100,50,0,620,621,3,112,56,0,621,622,3,100,50,0,622,624,1,
    0,0,0,623,620,1,0,0,0,624,627,1,0,0,0,625,623,1,0,0,0,625,626,1,0,0,0,
    626,99,1,0,0,0,627,625,1,0,0,0,628,634,3,102,51,0,629,630,3,114,57,0,
    630,631,3,102,51,0,631,633,1,0,0,0,632,629,1,0,0,0,633,636,1,0,0,0,634,
    632,1,0,0,0,634,635,1,0,0,0,635,101,1,0,0,0,636,634,1,0,0,0,637,638,5,
    52,0,0,638,641,3,102,51,0,639,641,3,104,52,0,640,637,1,0,0,0,640,639,
    1,0,0,0,641,103,1,0,0,0,642,654,5,67,0,0,643,654,5,68,0,0,644,654,5,30,
    0,0,645,654,5,31,0,0,646,654,3,106,53,0,647,654,3,108,54,0,648,649,5,
    62,0,0,649,650,3,88,44,0,650,651,5,63,0,0,651,654,1,0,0,0,652,654,5,69,
    0,0,653,642,1,0,0,0,653,643,1,0,0,0,653,644,1,0,0,0,653,645,1,0,0,0,653,
    646,1,0,0,0,653,647,1,0,0,0,653,648,1,0,0,0,653,652,1,0,0,0,654,105,1,
    0,0,0,655,656,5,69,0,0,656,665,5,62,0,0,657,662,3,88,44,0,658,659,5,64,
    0,0,659,661,3,88,44,0,660,658,1,0,0,0,661,664,1,0,0,0,662,660,1,0,0,0,
    662,663,1,0,0,0,663,666,1,0,0,0,664,662,1,0,0,0,665,657,1,0,0,0,665,666,
    1,0,0,0,666,667,1,0,0,0,667,668,5,63,0,0,668,107,1,0,0,0,669,670,5,31,
    0,0,670,671,5,61,0,0,671,697,5,69,0,0,672,673,5,68,0,0,673,674,5,61,0,
    0,674,697,5,69,0,0,675,676,5,69,0,0,676,677,5,61,0,0,677,697,5,69,0,0,
    678,679,5,31,0,0,679,680,5,61,0,0,680,681,5,62,0,0,681,682,3,88,44,0,
    682,683,5,63,0,0,683,697,1,0,0,0,684,685,5,68,0,0,685,686,5,61,0,0,686,
    687,5,62,0,0,687,688,3,88,44,0,688,689,5,63,0,0,689,697,1,0,0,0,690,691,
    5,69,0,0,691,692,5,61,0,0,692,693,5,62,0,0,693,694,3,88,44,0,694,695,
    5,63,0,0,695,697,1,0,0,0,696,669,1,0,0,0,696,672,1,0,0,0,696,675,1,0,
    0,0,696,678,1,0,0,0,696,684,1,0,0,0,696,690,1,0,0,0,697,109,1,0,0,0,698,
    699,7,4,0,0,699,111,1,0,0,0,700,701,7,5,0,0,701,113,1,0,0,0,702,703,7,
    6,0,0,703,115,1,0,0,0,79,119,124,129,133,138,145,153,168,176,183,188,
    201,208,216,231,237,245,249,251,257,265,269,271,277,285,289,295,303,307,
    309,321,327,335,345,355,363,377,379,382,392,395,399,408,412,416,420,428,
    433,438,442,447,454,459,462,476,483,509,513,518,522,525,530,537,543,552,
    568,572,586,597,605,611,617,625,634,640,653,662,665,696
  };
  staticData->serializedATN = antlr4::atn::SerializedATNView(serializedATNSegment, sizeof(serializedATNSegment) / sizeof(serializedATNSegment[0]));

  antlr4::atn::ATNDeserializer deserializer;
  staticData->atn = deserializer.deserialize(staticData->serializedATN);

  const size_t count = staticData->atn->getNumberOfDecisions();
  staticData->decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    staticData->decisionToDFA.emplace_back(staticData->atn->getDecisionState(i), i);
  }
  postanvilParserStaticData = std::move(staticData);
}

}

PostAnvilParser::PostAnvilParser(TokenStream *input) : PostAnvilParser(input, antlr4::atn::ParserATNSimulatorOptions()) {}

PostAnvilParser::PostAnvilParser(TokenStream *input, const antlr4::atn::ParserATNSimulatorOptions &options) : Parser(input) {
  PostAnvilParser::initialize();
  _interpreter = new atn::ParserATNSimulator(this, *postanvilParserStaticData->atn, postanvilParserStaticData->decisionToDFA, postanvilParserStaticData->sharedContextCache, options);
}

PostAnvilParser::~PostAnvilParser() {
  delete _interpreter;
}

const atn::ATN& PostAnvilParser::getATN() const {
  return *postanvilParserStaticData->atn;
}

std::string PostAnvilParser::getGrammarFileName() const {
  return "PostAnvil.g4";
}

const std::vector<std::string>& PostAnvilParser::getRuleNames() const {
  return postanvilParserStaticData->ruleNames;
}

const dfa::Vocabulary& PostAnvilParser::getVocabulary() const {
  return postanvilParserStaticData->vocabulary;
}

antlr4::atn::SerializedATNView PostAnvilParser::getSerializedATN() const {
  return postanvilParserStaticData->serializedATN;
}


//----------------- ProgramContext ------------------------------------------------------------------

PostAnvilParser::ProgramContext::ProgramContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::ProgramContext::EOF() {
  return getToken(PostAnvilParser::EOF, 0);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::ProgramContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::ProgramContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}

std::vector<PostAnvilParser::DeclarationContext *> PostAnvilParser::ProgramContext::declaration() {
  return getRuleContexts<PostAnvilParser::DeclarationContext>();
}

PostAnvilParser::DeclarationContext* PostAnvilParser::ProgramContext::declaration(size_t i) {
  return getRuleContext<PostAnvilParser::DeclarationContext>(i);
}

std::vector<PostAnvilParser::Rule_Context *> PostAnvilParser::ProgramContext::rule_() {
  return getRuleContexts<PostAnvilParser::Rule_Context>();
}

PostAnvilParser::Rule_Context* PostAnvilParser::ProgramContext::rule_(size_t i) {
  return getRuleContext<PostAnvilParser::Rule_Context>(i);
}


size_t PostAnvilParser::ProgramContext::getRuleIndex() const {
  return PostAnvilParser::RuleProgram;
}

void PostAnvilParser::ProgramContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProgram(this);
}

void PostAnvilParser::ProgramContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProgram(this);
}


std::any PostAnvilParser::ProgramContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitProgram(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ProgramContext* PostAnvilParser::program() {
  ProgramContext *_localctx = _tracker.createInstance<ProgramContext>(_ctx, getState());
  enterRule(_localctx, 0, PostAnvilParser::RuleProgram);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(119);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::NEWLINE) {
      setState(116);
      newlines();
      setState(121);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(133);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 3, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(124);
        _errHandler->sync(this);
        switch (_input->LA(1)) {
          case PostAnvilParser::KW_REMEMBER:
          case PostAnvilParser::KW_STATE:
          case PostAnvilParser::KW_NEXT:
          case PostAnvilParser::IMPORT:
          case PostAnvilParser::EXPORT:
          case PostAnvilParser::NUM:
          case PostAnvilParser::STR:
          case PostAnvilParser::BOOL:
          case PostAnvilParser::INST:
          case PostAnvilParser::ANY:
          case PostAnvilParser::IDENTIFIER: {
            setState(122);
            declaration();
            break;
          }

          case PostAnvilParser::RULE: {
            setState(123);
            rule_();
            break;
          }

        default:
          throw NoViableAltException(this);
        }
        setState(127);
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(126);
          newlines();
          setState(129);
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == PostAnvilParser::NEWLINE); 
      }
      setState(135);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 3, _ctx);
    }
    setState(138);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::KW_REMEMBER:
      case PostAnvilParser::KW_STATE:
      case PostAnvilParser::KW_NEXT:
      case PostAnvilParser::IMPORT:
      case PostAnvilParser::EXPORT:
      case PostAnvilParser::NUM:
      case PostAnvilParser::STR:
      case PostAnvilParser::BOOL:
      case PostAnvilParser::INST:
      case PostAnvilParser::ANY:
      case PostAnvilParser::IDENTIFIER: {
        setState(136);
        declaration();
        break;
      }

      case PostAnvilParser::RULE: {
        setState(137);
        rule_();
        break;
      }

      case PostAnvilParser::EOF: {
        break;
      }

    default:
      break;
    }
    setState(140);
    match(PostAnvilParser::EOF);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NewlinesContext ------------------------------------------------------------------

PostAnvilParser::NewlinesContext::NewlinesContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> PostAnvilParser::NewlinesContext::NEWLINE() {
  return getTokens(PostAnvilParser::NEWLINE);
}

tree::TerminalNode* PostAnvilParser::NewlinesContext::NEWLINE(size_t i) {
  return getToken(PostAnvilParser::NEWLINE, i);
}


size_t PostAnvilParser::NewlinesContext::getRuleIndex() const {
  return PostAnvilParser::RuleNewlines;
}

void PostAnvilParser::NewlinesContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNewlines(this);
}

void PostAnvilParser::NewlinesContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNewlines(this);
}


std::any PostAnvilParser::NewlinesContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitNewlines(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::newlines() {
  NewlinesContext *_localctx = _tracker.createInstance<NewlinesContext>(_ctx, getState());
  enterRule(_localctx, 2, PostAnvilParser::RuleNewlines);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(143);
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(142);
              match(PostAnvilParser::NEWLINE);
              break;
            }

      default:
        throw NoViableAltException(this);
      }
      setState(145);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 5, _ctx);
    } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DeclarationContext ------------------------------------------------------------------

PostAnvilParser::DeclarationContext::DeclarationContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::ImportDefContext* PostAnvilParser::DeclarationContext::importDef() {
  return getRuleContext<PostAnvilParser::ImportDefContext>(0);
}

PostAnvilParser::ExportDefContext* PostAnvilParser::DeclarationContext::exportDef() {
  return getRuleContext<PostAnvilParser::ExportDefContext>(0);
}

PostAnvilParser::GlobalDefContext* PostAnvilParser::DeclarationContext::globalDef() {
  return getRuleContext<PostAnvilParser::GlobalDefContext>(0);
}

PostAnvilParser::RememberDefContext* PostAnvilParser::DeclarationContext::rememberDef() {
  return getRuleContext<PostAnvilParser::RememberDefContext>(0);
}

PostAnvilParser::StateDefContext* PostAnvilParser::DeclarationContext::stateDef() {
  return getRuleContext<PostAnvilParser::StateDefContext>(0);
}

PostAnvilParser::NextDefContext* PostAnvilParser::DeclarationContext::nextDef() {
  return getRuleContext<PostAnvilParser::NextDefContext>(0);
}


size_t PostAnvilParser::DeclarationContext::getRuleIndex() const {
  return PostAnvilParser::RuleDeclaration;
}

void PostAnvilParser::DeclarationContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDeclaration(this);
}

void PostAnvilParser::DeclarationContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDeclaration(this);
}


std::any PostAnvilParser::DeclarationContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitDeclaration(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::DeclarationContext* PostAnvilParser::declaration() {
  DeclarationContext *_localctx = _tracker.createInstance<DeclarationContext>(_ctx, getState());
  enterRule(_localctx, 4, PostAnvilParser::RuleDeclaration);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(153);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::IMPORT: {
        enterOuterAlt(_localctx, 1);
        setState(147);
        importDef();
        break;
      }

      case PostAnvilParser::EXPORT: {
        enterOuterAlt(_localctx, 2);
        setState(148);
        exportDef();
        break;
      }

      case PostAnvilParser::NUM:
      case PostAnvilParser::STR:
      case PostAnvilParser::BOOL:
      case PostAnvilParser::INST:
      case PostAnvilParser::ANY:
      case PostAnvilParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 3);
        setState(149);
        globalDef();
        break;
      }

      case PostAnvilParser::KW_REMEMBER: {
        enterOuterAlt(_localctx, 4);
        setState(150);
        rememberDef();
        break;
      }

      case PostAnvilParser::KW_STATE: {
        enterOuterAlt(_localctx, 5);
        setState(151);
        stateDef();
        break;
      }

      case PostAnvilParser::KW_NEXT: {
        enterOuterAlt(_localctx, 6);
        setState(152);
        nextDef();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- RememberDefContext ------------------------------------------------------------------

PostAnvilParser::RememberDefContext::RememberDefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::KW_REMEMBER() {
  return getToken(PostAnvilParser::KW_REMEMBER, 0);
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::FROM() {
  return getToken(PostAnvilParser::FROM, 0);
}

PostAnvilParser::Class_exprContext* PostAnvilParser::RememberDefContext::class_expr() {
  return getRuleContext<PostAnvilParser::Class_exprContext>(0);
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::KW_FIELDS() {
  return getToken(PostAnvilParser::KW_FIELDS, 0);
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

std::vector<PostAnvilParser::ProjectionContext *> PostAnvilParser::RememberDefContext::projection() {
  return getRuleContexts<PostAnvilParser::ProjectionContext>();
}

PostAnvilParser::ProjectionContext* PostAnvilParser::RememberDefContext::projection(size_t i) {
  return getRuleContext<PostAnvilParser::ProjectionContext>(i);
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

std::vector<tree::TerminalNode *> PostAnvilParser::RememberDefContext::IDENTIFIER() {
  return getTokens(PostAnvilParser::IDENTIFIER);
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::IDENTIFIER(size_t i) {
  return getToken(PostAnvilParser::IDENTIFIER, i);
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::NUMBER() {
  return getToken(PostAnvilParser::NUMBER, 0);
}

std::vector<tree::TerminalNode *> PostAnvilParser::RememberDefContext::COMMA() {
  return getTokens(PostAnvilParser::COMMA);
}

tree::TerminalNode* PostAnvilParser::RememberDefContext::COMMA(size_t i) {
  return getToken(PostAnvilParser::COMMA, i);
}


size_t PostAnvilParser::RememberDefContext::getRuleIndex() const {
  return PostAnvilParser::RuleRememberDef;
}

void PostAnvilParser::RememberDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterRememberDef(this);
}

void PostAnvilParser::RememberDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitRememberDef(this);
}


std::any PostAnvilParser::RememberDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitRememberDef(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::RememberDefContext* PostAnvilParser::rememberDef() {
  RememberDefContext *_localctx = _tracker.createInstance<RememberDefContext>(_ctx, getState());
  enterRule(_localctx, 6, PostAnvilParser::RuleRememberDef);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(155);
    match(PostAnvilParser::KW_REMEMBER);
    setState(156);
    antlrcpp::downCast<RememberDefContext *>(_localctx)->name = match(PostAnvilParser::IDENTIFIER);
    setState(157);
    match(PostAnvilParser::FROM);
    setState(158);
    class_expr();
    setState(159);
    antlrcpp::downCast<RememberDefContext *>(_localctx)->keep = match(PostAnvilParser::IDENTIFIER);
    setState(160);
    antlrcpp::downCast<RememberDefContext *>(_localctx)->depth = match(PostAnvilParser::NUMBER);
    setState(161);
    match(PostAnvilParser::KW_FIELDS);
    setState(162);
    match(PostAnvilParser::LPAREN);
    setState(163);
    projection();
    setState(168);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::COMMA) {
      setState(164);
      match(PostAnvilParser::COMMA);
      setState(165);
      projection();
      setState(170);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(171);
    match(PostAnvilParser::RPAREN);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ProjectionContext ------------------------------------------------------------------

PostAnvilParser::ProjectionContext::ProjectionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::ProjectionContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

PostAnvilParser::TypeContext* PostAnvilParser::ProjectionContext::type() {
  return getRuleContext<PostAnvilParser::TypeContext>(0);
}


size_t PostAnvilParser::ProjectionContext::getRuleIndex() const {
  return PostAnvilParser::RuleProjection;
}

void PostAnvilParser::ProjectionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProjection(this);
}

void PostAnvilParser::ProjectionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProjection(this);
}


std::any PostAnvilParser::ProjectionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitProjection(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ProjectionContext* PostAnvilParser::projection() {
  ProjectionContext *_localctx = _tracker.createInstance<ProjectionContext>(_ctx, getState());
  enterRule(_localctx, 8, PostAnvilParser::RuleProjection);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(173);
    match(PostAnvilParser::IDENTIFIER);
    setState(176);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::T__0) {
      setState(174);
      match(PostAnvilParser::T__0);
      setState(175);
      type();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StateDefContext ------------------------------------------------------------------

PostAnvilParser::StateDefContext::StateDefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::StateDefContext::KW_STATE() {
  return getToken(PostAnvilParser::KW_STATE, 0);
}

PostAnvilParser::TypeContext* PostAnvilParser::StateDefContext::type() {
  return getRuleContext<PostAnvilParser::TypeContext>(0);
}

tree::TerminalNode* PostAnvilParser::StateDefContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::StateDefContext::ASSIGN() {
  return getToken(PostAnvilParser::ASSIGN, 0);
}

tree::TerminalNode* PostAnvilParser::StateDefContext::NUMBER() {
  return getToken(PostAnvilParser::NUMBER, 0);
}

tree::TerminalNode* PostAnvilParser::StateDefContext::STRING() {
  return getToken(PostAnvilParser::STRING, 0);
}

tree::TerminalNode* PostAnvilParser::StateDefContext::BOOL_LIT() {
  return getToken(PostAnvilParser::BOOL_LIT, 0);
}

tree::TerminalNode* PostAnvilParser::StateDefContext::MINUS() {
  return getToken(PostAnvilParser::MINUS, 0);
}


size_t PostAnvilParser::StateDefContext::getRuleIndex() const {
  return PostAnvilParser::RuleStateDef;
}

void PostAnvilParser::StateDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStateDef(this);
}

void PostAnvilParser::StateDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStateDef(this);
}


std::any PostAnvilParser::StateDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStateDef(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::StateDefContext* PostAnvilParser::stateDef() {
  StateDefContext *_localctx = _tracker.createInstance<StateDefContext>(_ctx, getState());
  enterRule(_localctx, 10, PostAnvilParser::RuleStateDef);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(178);
    match(PostAnvilParser::KW_STATE);
    setState(179);
    type();
    setState(180);
    match(PostAnvilParser::IDENTIFIER);
    setState(181);
    match(PostAnvilParser::ASSIGN);
    setState(188);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::MINUS:
      case PostAnvilParser::NUMBER: {
        setState(183);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == PostAnvilParser::MINUS) {
          setState(182);
          match(PostAnvilParser::MINUS);
        }
        setState(185);
        match(PostAnvilParser::NUMBER);
        break;
      }

      case PostAnvilParser::STRING: {
        setState(186);
        match(PostAnvilParser::STRING);
        break;
      }

      case PostAnvilParser::BOOL_LIT: {
        setState(187);
        match(PostAnvilParser::BOOL_LIT);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NextDefContext ------------------------------------------------------------------

PostAnvilParser::NextDefContext::NextDefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::NextDefContext::KW_NEXT() {
  return getToken(PostAnvilParser::KW_NEXT, 0);
}

tree::TerminalNode* PostAnvilParser::NextDefContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::NextDefContext::ASSIGN() {
  return getToken(PostAnvilParser::ASSIGN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::NextDefContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}


size_t PostAnvilParser::NextDefContext::getRuleIndex() const {
  return PostAnvilParser::RuleNextDef;
}

void PostAnvilParser::NextDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNextDef(this);
}

void PostAnvilParser::NextDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNextDef(this);
}


std::any PostAnvilParser::NextDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitNextDef(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::NextDefContext* PostAnvilParser::nextDef() {
  NextDefContext *_localctx = _tracker.createInstance<NextDefContext>(_ctx, getState());
  enterRule(_localctx, 12, PostAnvilParser::RuleNextDef);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(190);
    match(PostAnvilParser::KW_NEXT);
    setState(191);
    match(PostAnvilParser::IDENTIFIER);
    setState(192);
    match(PostAnvilParser::ASSIGN);
    setState(193);
    expr();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ImportDefContext ------------------------------------------------------------------

PostAnvilParser::ImportDefContext::ImportDefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::ImportDefContext::IMPORT() {
  return getToken(PostAnvilParser::IMPORT, 0);
}

std::vector<PostAnvilParser::ImportItemContext *> PostAnvilParser::ImportDefContext::importItem() {
  return getRuleContexts<PostAnvilParser::ImportItemContext>();
}

PostAnvilParser::ImportItemContext* PostAnvilParser::ImportDefContext::importItem(size_t i) {
  return getRuleContext<PostAnvilParser::ImportItemContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::ImportDefContext::COMMA() {
  return getTokens(PostAnvilParser::COMMA);
}

tree::TerminalNode* PostAnvilParser::ImportDefContext::COMMA(size_t i) {
  return getToken(PostAnvilParser::COMMA, i);
}


size_t PostAnvilParser::ImportDefContext::getRuleIndex() const {
  return PostAnvilParser::RuleImportDef;
}

void PostAnvilParser::ImportDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterImportDef(this);
}

void PostAnvilParser::ImportDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitImportDef(this);
}


std::any PostAnvilParser::ImportDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitImportDef(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ImportDefContext* PostAnvilParser::importDef() {
  ImportDefContext *_localctx = _tracker.createInstance<ImportDefContext>(_ctx, getState());
  enterRule(_localctx, 14, PostAnvilParser::RuleImportDef);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(195);
    match(PostAnvilParser::IMPORT);
    setState(196);
    importItem();
    setState(201);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::COMMA) {
      setState(197);
      match(PostAnvilParser::COMMA);
      setState(198);
      importItem();
      setState(203);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ImportItemContext ------------------------------------------------------------------

PostAnvilParser::ImportItemContext::ImportItemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::TypeContext* PostAnvilParser::ImportItemContext::type() {
  return getRuleContext<PostAnvilParser::TypeContext>(0);
}

std::vector<tree::TerminalNode *> PostAnvilParser::ImportItemContext::IDENTIFIER() {
  return getTokens(PostAnvilParser::IDENTIFIER);
}

tree::TerminalNode* PostAnvilParser::ImportItemContext::IDENTIFIER(size_t i) {
  return getToken(PostAnvilParser::IDENTIFIER, i);
}

tree::TerminalNode* PostAnvilParser::ImportItemContext::AS() {
  return getToken(PostAnvilParser::AS, 0);
}


size_t PostAnvilParser::ImportItemContext::getRuleIndex() const {
  return PostAnvilParser::RuleImportItem;
}

void PostAnvilParser::ImportItemContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterImportItem(this);
}

void PostAnvilParser::ImportItemContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitImportItem(this);
}


std::any PostAnvilParser::ImportItemContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitImportItem(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ImportItemContext* PostAnvilParser::importItem() {
  ImportItemContext *_localctx = _tracker.createInstance<ImportItemContext>(_ctx, getState());
  enterRule(_localctx, 16, PostAnvilParser::RuleImportItem);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(204);
    type();
    setState(205);
    antlrcpp::downCast<ImportItemContext *>(_localctx)->host = match(PostAnvilParser::IDENTIFIER);
    setState(208);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::AS) {
      setState(206);
      match(PostAnvilParser::AS);
      setState(207);
      antlrcpp::downCast<ImportItemContext *>(_localctx)->local = match(PostAnvilParser::IDENTIFIER);
    }

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExportDefContext ------------------------------------------------------------------

PostAnvilParser::ExportDefContext::ExportDefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::ExportDefContext::EXPORT() {
  return getToken(PostAnvilParser::EXPORT, 0);
}

std::vector<PostAnvilParser::ExportItemContext *> PostAnvilParser::ExportDefContext::exportItem() {
  return getRuleContexts<PostAnvilParser::ExportItemContext>();
}

PostAnvilParser::ExportItemContext* PostAnvilParser::ExportDefContext::exportItem(size_t i) {
  return getRuleContext<PostAnvilParser::ExportItemContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::ExportDefContext::COMMA() {
  return getTokens(PostAnvilParser::COMMA);
}

tree::TerminalNode* PostAnvilParser::ExportDefContext::COMMA(size_t i) {
  return getToken(PostAnvilParser::COMMA, i);
}


size_t PostAnvilParser::ExportDefContext::getRuleIndex() const {
  return PostAnvilParser::RuleExportDef;
}

void PostAnvilParser::ExportDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExportDef(this);
}

void PostAnvilParser::ExportDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExportDef(this);
}


std::any PostAnvilParser::ExportDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitExportDef(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ExportDefContext* PostAnvilParser::exportDef() {
  ExportDefContext *_localctx = _tracker.createInstance<ExportDefContext>(_ctx, getState());
  enterRule(_localctx, 18, PostAnvilParser::RuleExportDef);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(210);
    match(PostAnvilParser::EXPORT);
    setState(211);
    exportItem();
    setState(216);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::COMMA) {
      setState(212);
      match(PostAnvilParser::COMMA);
      setState(213);
      exportItem();
      setState(218);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExportItemContext ------------------------------------------------------------------

PostAnvilParser::ExportItemContext::ExportItemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::ExprContext* PostAnvilParser::ExportItemContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

tree::TerminalNode* PostAnvilParser::ExportItemContext::AS() {
  return getToken(PostAnvilParser::AS, 0);
}

tree::TerminalNode* PostAnvilParser::ExportItemContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}


size_t PostAnvilParser::ExportItemContext::getRuleIndex() const {
  return PostAnvilParser::RuleExportItem;
}

void PostAnvilParser::ExportItemContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExportItem(this);
}

void PostAnvilParser::ExportItemContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExportItem(this);
}


std::any PostAnvilParser::ExportItemContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitExportItem(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ExportItemContext* PostAnvilParser::exportItem() {
  ExportItemContext *_localctx = _tracker.createInstance<ExportItemContext>(_ctx, getState());
  enterRule(_localctx, 20, PostAnvilParser::RuleExportItem);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(219);
    expr();
    setState(220);
    match(PostAnvilParser::AS);
    setState(221);
    antlrcpp::downCast<ExportItemContext *>(_localctx)->host = match(PostAnvilParser::IDENTIFIER);

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- GlobalDefContext ------------------------------------------------------------------

PostAnvilParser::GlobalDefContext::GlobalDefContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::TypeContext* PostAnvilParser::GlobalDefContext::type() {
  return getRuleContext<PostAnvilParser::TypeContext>(0);
}

tree::TerminalNode* PostAnvilParser::GlobalDefContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::GlobalDefContext::ASSIGN() {
  return getToken(PostAnvilParser::ASSIGN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::GlobalDefContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}


size_t PostAnvilParser::GlobalDefContext::getRuleIndex() const {
  return PostAnvilParser::RuleGlobalDef;
}

void PostAnvilParser::GlobalDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGlobalDef(this);
}

void PostAnvilParser::GlobalDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGlobalDef(this);
}


std::any PostAnvilParser::GlobalDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitGlobalDef(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::GlobalDefContext* PostAnvilParser::globalDef() {
  GlobalDefContext *_localctx = _tracker.createInstance<GlobalDefContext>(_ctx, getState());
  enterRule(_localctx, 22, PostAnvilParser::RuleGlobalDef);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(231);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::NUM:
      case PostAnvilParser::STR:
      case PostAnvilParser::BOOL:
      case PostAnvilParser::INST:
      case PostAnvilParser::ANY: {
        enterOuterAlt(_localctx, 1);
        setState(223);
        type();
        setState(224);
        match(PostAnvilParser::IDENTIFIER);
        setState(225);
        match(PostAnvilParser::ASSIGN);
        setState(226);
        expr();
        break;
      }

      case PostAnvilParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 2);
        setState(228);
        match(PostAnvilParser::IDENTIFIER);
        setState(229);
        match(PostAnvilParser::ASSIGN);
        setState(230);
        expr();
        break;
      }

    default:
      throw NoViableAltException(this);
    }

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TypeContext ------------------------------------------------------------------

PostAnvilParser::TypeContext::TypeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::TypeContext::NUM() {
  return getToken(PostAnvilParser::NUM, 0);
}

tree::TerminalNode* PostAnvilParser::TypeContext::STR() {
  return getToken(PostAnvilParser::STR, 0);
}

tree::TerminalNode* PostAnvilParser::TypeContext::BOOL() {
  return getToken(PostAnvilParser::BOOL, 0);
}

tree::TerminalNode* PostAnvilParser::TypeContext::INST() {
  return getToken(PostAnvilParser::INST, 0);
}

tree::TerminalNode* PostAnvilParser::TypeContext::ANY() {
  return getToken(PostAnvilParser::ANY, 0);
}


size_t PostAnvilParser::TypeContext::getRuleIndex() const {
  return PostAnvilParser::RuleType;
}

void PostAnvilParser::TypeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterType(this);
}

void PostAnvilParser::TypeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitType(this);
}


std::any PostAnvilParser::TypeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitType(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::TypeContext* PostAnvilParser::type() {
  TypeContext *_localctx = _tracker.createInstance<TypeContext>(_ctx, getState());
  enterRule(_localctx, 24, PostAnvilParser::RuleType);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(233);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 133143986176) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Condition_blockContext ------------------------------------------------------------------

PostAnvilParser::Condition_blockContext::Condition_blockContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Condition_blockContext::LCURLY() {
  return getToken(PostAnvilParser::LCURLY, 0);
}

tree::TerminalNode* PostAnvilParser::Condition_blockContext::RCURLY() {
  return getToken(PostAnvilParser::RCURLY, 0);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::Condition_blockContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Condition_blockContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}

std::vector<PostAnvilParser::Bool_exprContext *> PostAnvilParser::Condition_blockContext::bool_expr() {
  return getRuleContexts<PostAnvilParser::Bool_exprContext>();
}

PostAnvilParser::Bool_exprContext* PostAnvilParser::Condition_blockContext::bool_expr(size_t i) {
  return getRuleContext<PostAnvilParser::Bool_exprContext>(i);
}


size_t PostAnvilParser::Condition_blockContext::getRuleIndex() const {
  return PostAnvilParser::RuleCondition_block;
}

void PostAnvilParser::Condition_blockContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCondition_block(this);
}

void PostAnvilParser::Condition_blockContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCondition_block(this);
}


std::any PostAnvilParser::Condition_blockContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitCondition_block(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Condition_blockContext* PostAnvilParser::condition_block() {
  Condition_blockContext *_localctx = _tracker.createInstance<Condition_blockContext>(_ctx, getState());
  enterRule(_localctx, 26, PostAnvilParser::RuleCondition_block);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(235);
    match(PostAnvilParser::LCURLY);
    setState(237);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(236);
      newlines();
    }
    setState(251);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 29) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 29)) & 1932743671815) != 0)) {
      setState(239);
      bool_expr();
      setState(245);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 16, _ctx);
      while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
        if (alt == 1) {
          setState(240);
          newlines();
          setState(241);
          bool_expr();
        }
        setState(247);
        _errHandler->sync(this);
        alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 16, _ctx);
      }
      setState(249);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == PostAnvilParser::NEWLINE) {
        setState(248);
        newlines();
      }
    }
    setState(253);
    match(PostAnvilParser::RCURLY);

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Attr_blockContext ------------------------------------------------------------------

PostAnvilParser::Attr_blockContext::Attr_blockContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Attr_blockContext::LCURLY() {
  return getToken(PostAnvilParser::LCURLY, 0);
}

tree::TerminalNode* PostAnvilParser::Attr_blockContext::RCURLY() {
  return getToken(PostAnvilParser::RCURLY, 0);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::Attr_blockContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Attr_blockContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}

std::vector<PostAnvilParser::Attr_defContext *> PostAnvilParser::Attr_blockContext::attr_def() {
  return getRuleContexts<PostAnvilParser::Attr_defContext>();
}

PostAnvilParser::Attr_defContext* PostAnvilParser::Attr_blockContext::attr_def(size_t i) {
  return getRuleContext<PostAnvilParser::Attr_defContext>(i);
}


size_t PostAnvilParser::Attr_blockContext::getRuleIndex() const {
  return PostAnvilParser::RuleAttr_block;
}

void PostAnvilParser::Attr_blockContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAttr_block(this);
}

void PostAnvilParser::Attr_blockContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAttr_block(this);
}


std::any PostAnvilParser::Attr_blockContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitAttr_block(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Attr_blockContext* PostAnvilParser::attr_block() {
  Attr_blockContext *_localctx = _tracker.createInstance<Attr_blockContext>(_ctx, getState());
  enterRule(_localctx, 28, PostAnvilParser::RuleAttr_block);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(255);
    match(PostAnvilParser::LCURLY);
    setState(257);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(256);
      newlines();
    }
    setState(271);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::SELF

    || _la == PostAnvilParser::STRING) {
      setState(259);
      attr_def();
      setState(265);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 20, _ctx);
      while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
        if (alt == 1) {
          setState(260);
          newlines();
          setState(261);
          attr_def();
        }
        setState(267);
        _errHandler->sync(this);
        alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 20, _ctx);
      }
      setState(269);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == PostAnvilParser::NEWLINE) {
        setState(268);
        newlines();
      }
    }
    setState(273);
    match(PostAnvilParser::RCURLY);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sort_blockContext ------------------------------------------------------------------

PostAnvilParser::Sort_blockContext::Sort_blockContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Sort_blockContext::LCURLY() {
  return getToken(PostAnvilParser::LCURLY, 0);
}

std::vector<PostAnvilParser::Sort_keyContext *> PostAnvilParser::Sort_blockContext::sort_key() {
  return getRuleContexts<PostAnvilParser::Sort_keyContext>();
}

PostAnvilParser::Sort_keyContext* PostAnvilParser::Sort_blockContext::sort_key(size_t i) {
  return getRuleContext<PostAnvilParser::Sort_keyContext>(i);
}

tree::TerminalNode* PostAnvilParser::Sort_blockContext::RCURLY() {
  return getToken(PostAnvilParser::RCURLY, 0);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::Sort_blockContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Sort_blockContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}


size_t PostAnvilParser::Sort_blockContext::getRuleIndex() const {
  return PostAnvilParser::RuleSort_block;
}

void PostAnvilParser::Sort_blockContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSort_block(this);
}

void PostAnvilParser::Sort_blockContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSort_block(this);
}


std::any PostAnvilParser::Sort_blockContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitSort_block(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Sort_blockContext* PostAnvilParser::sort_block() {
  Sort_blockContext *_localctx = _tracker.createInstance<Sort_blockContext>(_ctx, getState());
  enterRule(_localctx, 30, PostAnvilParser::RuleSort_block);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(275);
    match(PostAnvilParser::LCURLY);
    setState(277);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(276);
      newlines();
    }
    setState(279);
    sort_key();
    setState(285);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 24, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(280);
        newlines();
        setState(281);
        sort_key();
      }
      setState(287);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 24, _ctx);
    }
    setState(289);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(288);
      newlines();
    }
    setState(291);
    match(PostAnvilParser::RCURLY);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Stmt_blockContext ------------------------------------------------------------------

PostAnvilParser::Stmt_blockContext::Stmt_blockContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Stmt_blockContext::LCURLY() {
  return getToken(PostAnvilParser::LCURLY, 0);
}

tree::TerminalNode* PostAnvilParser::Stmt_blockContext::RCURLY() {
  return getToken(PostAnvilParser::RCURLY, 0);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::Stmt_blockContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Stmt_blockContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}

std::vector<PostAnvilParser::StatementContext *> PostAnvilParser::Stmt_blockContext::statement() {
  return getRuleContexts<PostAnvilParser::StatementContext>();
}

PostAnvilParser::StatementContext* PostAnvilParser::Stmt_blockContext::statement(size_t i) {
  return getRuleContext<PostAnvilParser::StatementContext>(i);
}


size_t PostAnvilParser::Stmt_blockContext::getRuleIndex() const {
  return PostAnvilParser::RuleStmt_block;
}

void PostAnvilParser::Stmt_blockContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmt_block(this);
}

void PostAnvilParser::Stmt_blockContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmt_block(this);
}


std::any PostAnvilParser::Stmt_blockContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmt_block(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::stmt_block() {
  Stmt_blockContext *_localctx = _tracker.createInstance<Stmt_blockContext>(_ctx, getState());
  enterRule(_localctx, 32, PostAnvilParser::RuleStmt_block);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(293);
    match(PostAnvilParser::LCURLY);
    setState(295);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(294);
      newlines();
    }
    setState(309);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 10) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 10)) & 1013314335544967201) != 0)) {
      setState(297);
      statement();
      setState(303);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 27, _ctx);
      while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
        if (alt == 1) {
          setState(298);
          newlines();
          setState(299);
          statement();
        }
        setState(305);
        _errHandler->sync(this);
        alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 27, _ctx);
      }
      setState(307);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == PostAnvilParser::NEWLINE) {
        setState(306);
        newlines();
      }
    }
    setState(311);
    match(PostAnvilParser::RCURLY);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Rule_Context ------------------------------------------------------------------

PostAnvilParser::Rule_Context::Rule_Context(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::Filter_ruleContext* PostAnvilParser::Rule_Context::filter_rule() {
  return getRuleContext<PostAnvilParser::Filter_ruleContext>(0);
}

PostAnvilParser::Attr_ruleContext* PostAnvilParser::Rule_Context::attr_rule() {
  return getRuleContext<PostAnvilParser::Attr_ruleContext>(0);
}

PostAnvilParser::Group_ruleContext* PostAnvilParser::Rule_Context::group_rule() {
  return getRuleContext<PostAnvilParser::Group_ruleContext>(0);
}

PostAnvilParser::Append_ruleContext* PostAnvilParser::Rule_Context::append_rule() {
  return getRuleContext<PostAnvilParser::Append_ruleContext>(0);
}

PostAnvilParser::Sort_ruleContext* PostAnvilParser::Rule_Context::sort_rule() {
  return getRuleContext<PostAnvilParser::Sort_ruleContext>(0);
}

PostAnvilParser::Select_ruleContext* PostAnvilParser::Rule_Context::select_rule() {
  return getRuleContext<PostAnvilParser::Select_ruleContext>(0);
}

PostAnvilParser::Fuse_ruleContext* PostAnvilParser::Rule_Context::fuse_rule() {
  return getRuleContext<PostAnvilParser::Fuse_ruleContext>(0);
}

PostAnvilParser::Func_ruleContext* PostAnvilParser::Rule_Context::func_rule() {
  return getRuleContext<PostAnvilParser::Func_ruleContext>(0);
}


size_t PostAnvilParser::Rule_Context::getRuleIndex() const {
  return PostAnvilParser::RuleRule_;
}

void PostAnvilParser::Rule_Context::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterRule_(this);
}

void PostAnvilParser::Rule_Context::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitRule_(this);
}


std::any PostAnvilParser::Rule_Context::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitRule_(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Rule_Context* PostAnvilParser::rule_() {
  Rule_Context *_localctx = _tracker.createInstance<Rule_Context>(_ctx, getState());
  enterRule(_localctx, 34, PostAnvilParser::RuleRule_);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(321);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 30, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(313);
      filter_rule();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(314);
      attr_rule();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(315);
      group_rule();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(316);
      append_rule();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(317);
      sort_rule();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(318);
      select_rule();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(319);
      fuse_rule();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(320);
      func_rule();
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Filter_ruleContext ------------------------------------------------------------------

PostAnvilParser::Filter_ruleContext::Filter_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Filter_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Filter_ruleContext::FILTER() {
  return getToken(PostAnvilParser::FILTER, 0);
}

PostAnvilParser::Class_selectorContext* PostAnvilParser::Filter_ruleContext::class_selector() {
  return getRuleContext<PostAnvilParser::Class_selectorContext>(0);
}

PostAnvilParser::Condition_blockContext* PostAnvilParser::Filter_ruleContext::condition_block() {
  return getRuleContext<PostAnvilParser::Condition_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Filter_ruleContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::Filter_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleFilter_rule;
}

void PostAnvilParser::Filter_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFilter_rule(this);
}

void PostAnvilParser::Filter_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFilter_rule(this);
}


std::any PostAnvilParser::Filter_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitFilter_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Filter_ruleContext* PostAnvilParser::filter_rule() {
  Filter_ruleContext *_localctx = _tracker.createInstance<Filter_ruleContext>(_ctx, getState());
  enterRule(_localctx, 36, PostAnvilParser::RuleFilter_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(323);
    match(PostAnvilParser::RULE);
    setState(324);
    match(PostAnvilParser::FILTER);
    setState(325);
    class_selector();
    setState(327);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(326);
      newlines();
    }
    setState(329);
    condition_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Attr_ruleContext ------------------------------------------------------------------

PostAnvilParser::Attr_ruleContext::Attr_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Attr_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Attr_ruleContext::ATTR() {
  return getToken(PostAnvilParser::ATTR, 0);
}

PostAnvilParser::Class_selectorContext* PostAnvilParser::Attr_ruleContext::class_selector() {
  return getRuleContext<PostAnvilParser::Class_selectorContext>(0);
}

PostAnvilParser::Attr_blockContext* PostAnvilParser::Attr_ruleContext::attr_block() {
  return getRuleContext<PostAnvilParser::Attr_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Attr_ruleContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::Attr_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleAttr_rule;
}

void PostAnvilParser::Attr_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAttr_rule(this);
}

void PostAnvilParser::Attr_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAttr_rule(this);
}


std::any PostAnvilParser::Attr_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitAttr_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Attr_ruleContext* PostAnvilParser::attr_rule() {
  Attr_ruleContext *_localctx = _tracker.createInstance<Attr_ruleContext>(_ctx, getState());
  enterRule(_localctx, 38, PostAnvilParser::RuleAttr_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(331);
    match(PostAnvilParser::RULE);
    setState(332);
    match(PostAnvilParser::ATTR);
    setState(333);
    class_selector();
    setState(335);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(334);
      newlines();
    }
    setState(337);
    attr_block();

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Group_ruleContext ------------------------------------------------------------------

PostAnvilParser::Group_ruleContext::Group_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Group_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Group_ruleContext::GROUP() {
  return getToken(PostAnvilParser::GROUP, 0);
}

PostAnvilParser::Class_exprContext* PostAnvilParser::Group_ruleContext::class_expr() {
  return getRuleContext<PostAnvilParser::Class_exprContext>(0);
}

tree::TerminalNode* PostAnvilParser::Group_ruleContext::FROM() {
  return getToken(PostAnvilParser::FROM, 0);
}

PostAnvilParser::Class_selectorContext* PostAnvilParser::Group_ruleContext::class_selector() {
  return getRuleContext<PostAnvilParser::Class_selectorContext>(0);
}

PostAnvilParser::Condition_blockContext* PostAnvilParser::Group_ruleContext::condition_block() {
  return getRuleContext<PostAnvilParser::Condition_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Group_ruleContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::Group_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleGroup_rule;
}

void PostAnvilParser::Group_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGroup_rule(this);
}

void PostAnvilParser::Group_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGroup_rule(this);
}


std::any PostAnvilParser::Group_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitGroup_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Group_ruleContext* PostAnvilParser::group_rule() {
  Group_ruleContext *_localctx = _tracker.createInstance<Group_ruleContext>(_ctx, getState());
  enterRule(_localctx, 40, PostAnvilParser::RuleGroup_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(339);
    match(PostAnvilParser::RULE);
    setState(340);
    match(PostAnvilParser::GROUP);
    setState(341);
    class_expr();
    setState(342);
    match(PostAnvilParser::FROM);
    setState(343);
    class_selector();
    setState(345);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(344);
      newlines();
    }
    setState(347);
    condition_block();

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Append_ruleContext ------------------------------------------------------------------

PostAnvilParser::Append_ruleContext::Append_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Append_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Append_ruleContext::APPEND() {
  return getToken(PostAnvilParser::APPEND, 0);
}

PostAnvilParser::Class_exprContext* PostAnvilParser::Append_ruleContext::class_expr() {
  return getRuleContext<PostAnvilParser::Class_exprContext>(0);
}

tree::TerminalNode* PostAnvilParser::Append_ruleContext::FROM() {
  return getToken(PostAnvilParser::FROM, 0);
}

PostAnvilParser::Class_selectorContext* PostAnvilParser::Append_ruleContext::class_selector() {
  return getRuleContext<PostAnvilParser::Class_selectorContext>(0);
}

PostAnvilParser::Condition_blockContext* PostAnvilParser::Append_ruleContext::condition_block() {
  return getRuleContext<PostAnvilParser::Condition_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Append_ruleContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::Append_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleAppend_rule;
}

void PostAnvilParser::Append_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAppend_rule(this);
}

void PostAnvilParser::Append_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAppend_rule(this);
}


std::any PostAnvilParser::Append_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitAppend_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Append_ruleContext* PostAnvilParser::append_rule() {
  Append_ruleContext *_localctx = _tracker.createInstance<Append_ruleContext>(_ctx, getState());
  enterRule(_localctx, 42, PostAnvilParser::RuleAppend_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(349);
    match(PostAnvilParser::RULE);
    setState(350);
    match(PostAnvilParser::APPEND);
    setState(351);
    class_expr();
    setState(352);
    match(PostAnvilParser::FROM);
    setState(353);
    class_selector();
    setState(355);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(354);
      newlines();
    }
    setState(357);
    condition_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sort_ruleContext ------------------------------------------------------------------

PostAnvilParser::Sort_ruleContext::Sort_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Sort_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Sort_ruleContext::SORT() {
  return getToken(PostAnvilParser::SORT, 0);
}

PostAnvilParser::Class_selectorContext* PostAnvilParser::Sort_ruleContext::class_selector() {
  return getRuleContext<PostAnvilParser::Class_selectorContext>(0);
}

PostAnvilParser::Sort_blockContext* PostAnvilParser::Sort_ruleContext::sort_block() {
  return getRuleContext<PostAnvilParser::Sort_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Sort_ruleContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::Sort_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleSort_rule;
}

void PostAnvilParser::Sort_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSort_rule(this);
}

void PostAnvilParser::Sort_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSort_rule(this);
}


std::any PostAnvilParser::Sort_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitSort_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Sort_ruleContext* PostAnvilParser::sort_rule() {
  Sort_ruleContext *_localctx = _tracker.createInstance<Sort_ruleContext>(_ctx, getState());
  enterRule(_localctx, 44, PostAnvilParser::RuleSort_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(359);
    match(PostAnvilParser::RULE);
    setState(360);
    match(PostAnvilParser::SORT);
    setState(361);
    class_selector();
    setState(363);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(362);
      newlines();
    }
    setState(365);
    sort_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Select_ruleContext ------------------------------------------------------------------

PostAnvilParser::Select_ruleContext::Select_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Select_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Select_ruleContext::SELECT() {
  return getToken(PostAnvilParser::SELECT, 0);
}

PostAnvilParser::Class_selectorContext* PostAnvilParser::Select_ruleContext::class_selector() {
  return getRuleContext<PostAnvilParser::Class_selectorContext>(0);
}

tree::TerminalNode* PostAnvilParser::Select_ruleContext::AS() {
  return getToken(PostAnvilParser::AS, 0);
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::Select_ruleContext::stmt_block() {
  return getRuleContext<PostAnvilParser::Stmt_blockContext>(0);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Select_ruleContext::IDENTIFIER() {
  return getTokens(PostAnvilParser::IDENTIFIER);
}

tree::TerminalNode* PostAnvilParser::Select_ruleContext::IDENTIFIER(size_t i) {
  return getToken(PostAnvilParser::IDENTIFIER, i);
}

tree::TerminalNode* PostAnvilParser::Select_ruleContext::KW_BY() {
  return getToken(PostAnvilParser::KW_BY, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::Select_ruleContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::DirectionContext* PostAnvilParser::Select_ruleContext::direction() {
  return getRuleContext<PostAnvilParser::DirectionContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Select_ruleContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}

tree::TerminalNode* PostAnvilParser::Select_ruleContext::KW_WRITE() {
  return getToken(PostAnvilParser::KW_WRITE, 0);
}


size_t PostAnvilParser::Select_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleSelect_rule;
}

void PostAnvilParser::Select_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSelect_rule(this);
}

void PostAnvilParser::Select_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSelect_rule(this);
}


std::any PostAnvilParser::Select_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitSelect_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Select_ruleContext* PostAnvilParser::select_rule() {
  Select_ruleContext *_localctx = _tracker.createInstance<Select_ruleContext>(_ctx, getState());
  enterRule(_localctx, 46, PostAnvilParser::RuleSelect_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(367);
    match(PostAnvilParser::RULE);
    setState(368);
    match(PostAnvilParser::SELECT);
    setState(369);
    class_selector();
    setState(370);
    match(PostAnvilParser::AS);
    setState(371);
    antlrcpp::downCast<Select_ruleContext *>(_localctx)->candidate = match(PostAnvilParser::IDENTIFIER);
    setState(379);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::KW_BY) {
      setState(372);
      match(PostAnvilParser::KW_BY);
      setState(373);
      expr();
      setState(374);
      direction();
      setState(377);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == PostAnvilParser::KW_WRITE) {
        setState(375);
        match(PostAnvilParser::KW_WRITE);
        setState(376);
        antlrcpp::downCast<Select_ruleContext *>(_localctx)->dest = match(PostAnvilParser::IDENTIFIER);
      }
    }
    setState(382);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(381);
      newlines();
    }
    setState(384);
    stmt_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Fuse_ruleContext ------------------------------------------------------------------

PostAnvilParser::Fuse_ruleContext::Fuse_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::KW_FUSE() {
  return getToken(PostAnvilParser::KW_FUSE, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::LCURLY() {
  return getToken(PostAnvilParser::LCURLY, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::KW_CONNECT() {
  return getToken(PostAnvilParser::KW_CONNECT, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::COMMA() {
  return getToken(PostAnvilParser::COMMA, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::KW_REDUCE() {
  return getToken(PostAnvilParser::KW_REDUCE, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::RCURLY() {
  return getToken(PostAnvilParser::RCURLY, 0);
}

std::vector<PostAnvilParser::Class_exprContext *> PostAnvilParser::Fuse_ruleContext::class_expr() {
  return getRuleContexts<PostAnvilParser::Class_exprContext>();
}

PostAnvilParser::Class_exprContext* PostAnvilParser::Fuse_ruleContext::class_expr(size_t i) {
  return getRuleContext<PostAnvilParser::Class_exprContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Fuse_ruleContext::IDENTIFIER() {
  return getTokens(PostAnvilParser::IDENTIFIER);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::IDENTIFIER(size_t i) {
  return getToken(PostAnvilParser::IDENTIFIER, i);
}

std::vector<PostAnvilParser::Stmt_blockContext *> PostAnvilParser::Fuse_ruleContext::stmt_block() {
  return getRuleContexts<PostAnvilParser::Stmt_blockContext>();
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::Fuse_ruleContext::stmt_block(size_t i) {
  return getRuleContext<PostAnvilParser::Stmt_blockContext>(i);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::KW_REPLACE() {
  return getToken(PostAnvilParser::KW_REPLACE, 0);
}

tree::TerminalNode* PostAnvilParser::Fuse_ruleContext::APPEND() {
  return getToken(PostAnvilParser::APPEND, 0);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::Fuse_ruleContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Fuse_ruleContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}


size_t PostAnvilParser::Fuse_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleFuse_rule;
}

void PostAnvilParser::Fuse_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFuse_rule(this);
}

void PostAnvilParser::Fuse_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFuse_rule(this);
}


std::any PostAnvilParser::Fuse_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitFuse_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Fuse_ruleContext* PostAnvilParser::fuse_rule() {
  Fuse_ruleContext *_localctx = _tracker.createInstance<Fuse_ruleContext>(_ctx, getState());
  enterRule(_localctx, 48, PostAnvilParser::RuleFuse_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(386);
    match(PostAnvilParser::RULE);
    setState(387);
    match(PostAnvilParser::KW_FUSE);
    setState(388);
    antlrcpp::downCast<Fuse_ruleContext *>(_localctx)->source = class_expr();
    setState(392);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::KW_REPLACE: {
        setState(389);
        match(PostAnvilParser::KW_REPLACE);
        break;
      }

      case PostAnvilParser::APPEND: {
        setState(390);
        match(PostAnvilParser::APPEND);
        setState(391);
        antlrcpp::downCast<Fuse_ruleContext *>(_localctx)->dest = class_expr();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(395);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(394);
      newlines();
    }
    setState(397);
    match(PostAnvilParser::LCURLY);
    setState(399);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(398);
      newlines();
    }
    setState(401);
    match(PostAnvilParser::KW_CONNECT);
    setState(402);
    match(PostAnvilParser::LPAREN);
    setState(403);
    antlrcpp::downCast<Fuse_ruleContext *>(_localctx)->left = match(PostAnvilParser::IDENTIFIER);
    setState(404);
    match(PostAnvilParser::COMMA);
    setState(405);
    antlrcpp::downCast<Fuse_ruleContext *>(_localctx)->right = match(PostAnvilParser::IDENTIFIER);
    setState(406);
    match(PostAnvilParser::RPAREN);
    setState(408);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(407);
      newlines();
    }
    setState(410);
    antlrcpp::downCast<Fuse_ruleContext *>(_localctx)->link = stmt_block();
    setState(412);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(411);
      newlines();
    }
    setState(414);
    match(PostAnvilParser::KW_REDUCE);
    setState(416);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(415);
      newlines();
    }
    setState(418);
    antlrcpp::downCast<Fuse_ruleContext *>(_localctx)->reduce = stmt_block();
    setState(420);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(419);
      newlines();
    }
    setState(422);
    match(PostAnvilParser::RCURLY);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Emit_boxContext ------------------------------------------------------------------

PostAnvilParser::Emit_boxContext::Emit_boxContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Emit_boxContext::KW_EMIT() {
  return getToken(PostAnvilParser::KW_EMIT, 0);
}

tree::TerminalNode* PostAnvilParser::Emit_boxContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

std::vector<PostAnvilParser::ExprContext *> PostAnvilParser::Emit_boxContext::expr() {
  return getRuleContexts<PostAnvilParser::ExprContext>();
}

PostAnvilParser::ExprContext* PostAnvilParser::Emit_boxContext::expr(size_t i) {
  return getRuleContext<PostAnvilParser::ExprContext>(i);
}

tree::TerminalNode* PostAnvilParser::Emit_boxContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Emit_boxContext::IDENTIFIER() {
  return getTokens(PostAnvilParser::IDENTIFIER);
}

tree::TerminalNode* PostAnvilParser::Emit_boxContext::IDENTIFIER(size_t i) {
  return getToken(PostAnvilParser::IDENTIFIER, i);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::Emit_boxContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Emit_boxContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Emit_boxContext::COMMA() {
  return getTokens(PostAnvilParser::COMMA);
}

tree::TerminalNode* PostAnvilParser::Emit_boxContext::COMMA(size_t i) {
  return getToken(PostAnvilParser::COMMA, i);
}


size_t PostAnvilParser::Emit_boxContext::getRuleIndex() const {
  return PostAnvilParser::RuleEmit_box;
}

void PostAnvilParser::Emit_boxContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEmit_box(this);
}

void PostAnvilParser::Emit_boxContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEmit_box(this);
}


std::any PostAnvilParser::Emit_boxContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitEmit_box(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Emit_boxContext* PostAnvilParser::emit_box() {
  Emit_boxContext *_localctx = _tracker.createInstance<Emit_boxContext>(_ctx, getState());
  enterRule(_localctx, 50, PostAnvilParser::RuleEmit_box);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(424);
    match(PostAnvilParser::KW_EMIT);
    setState(425);
    antlrcpp::downCast<Emit_boxContext *>(_localctx)->constructor = match(PostAnvilParser::IDENTIFIER);
    setState(426);
    match(PostAnvilParser::LPAREN);
    setState(428);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(427);
      newlines();
    }
    setState(430);
    expr();
    setState(438);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::COMMA) {
      setState(431);
      match(PostAnvilParser::COMMA);
      setState(433);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == PostAnvilParser::NEWLINE) {
        setState(432);
        newlines();
      }
      setState(435);
      expr();
      setState(440);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(442);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(441);
      newlines();
    }
    setState(444);
    match(PostAnvilParser::RPAREN);
    setState(447);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::IDENTIFIER) {
      setState(445);
      antlrcpp::downCast<Emit_boxContext *>(_localctx)->mask = match(PostAnvilParser::IDENTIFIER);
      setState(446);
      antlrcpp::downCast<Emit_boxContext *>(_localctx)->policy = match(PostAnvilParser::IDENTIFIER);
    }

  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Func_ruleContext ------------------------------------------------------------------

PostAnvilParser::Func_ruleContext::Func_ruleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Func_ruleContext::RULE() {
  return getToken(PostAnvilParser::RULE, 0);
}

tree::TerminalNode* PostAnvilParser::Func_ruleContext::FUNC() {
  return getToken(PostAnvilParser::FUNC, 0);
}

tree::TerminalNode* PostAnvilParser::Func_ruleContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

tree::TerminalNode* PostAnvilParser::Func_ruleContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::Func_ruleContext::stmt_block() {
  return getRuleContext<PostAnvilParser::Stmt_blockContext>(0);
}

tree::TerminalNode* PostAnvilParser::Func_ruleContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

PostAnvilParser::Typed_paramsContext* PostAnvilParser::Func_ruleContext::typed_params() {
  return getRuleContext<PostAnvilParser::Typed_paramsContext>(0);
}

tree::TerminalNode* PostAnvilParser::Func_ruleContext::ARROW() {
  return getToken(PostAnvilParser::ARROW, 0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::Func_ruleContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}

PostAnvilParser::TypeContext* PostAnvilParser::Func_ruleContext::type() {
  return getRuleContext<PostAnvilParser::TypeContext>(0);
}


size_t PostAnvilParser::Func_ruleContext::getRuleIndex() const {
  return PostAnvilParser::RuleFunc_rule;
}

void PostAnvilParser::Func_ruleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunc_rule(this);
}

void PostAnvilParser::Func_ruleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunc_rule(this);
}


std::any PostAnvilParser::Func_ruleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitFunc_rule(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Func_ruleContext* PostAnvilParser::func_rule() {
  Func_ruleContext *_localctx = _tracker.createInstance<Func_ruleContext>(_ctx, getState());
  enterRule(_localctx, 52, PostAnvilParser::RuleFunc_rule);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(449);
    match(PostAnvilParser::RULE);
    setState(450);
    match(PostAnvilParser::FUNC);
    setState(451);
    antlrcpp::downCast<Func_ruleContext *>(_localctx)->name = match(PostAnvilParser::IDENTIFIER);
    setState(452);
    match(PostAnvilParser::LPAREN);
    setState(454);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::IDENTIFIER) {
      setState(453);
      typed_params();
    }
    setState(456);
    match(PostAnvilParser::RPAREN);
    setState(459);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::ARROW) {
      setState(457);
      match(PostAnvilParser::ARROW);
      setState(458);
      antlrcpp::downCast<Func_ruleContext *>(_localctx)->return_type = type();
    }
    setState(462);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(461);
      newlines();
    }
    setState(464);
    stmt_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Attr_defContext ------------------------------------------------------------------

PostAnvilParser::Attr_defContext::Attr_defContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::Attr_lvalueContext* PostAnvilParser::Attr_defContext::attr_lvalue() {
  return getRuleContext<PostAnvilParser::Attr_lvalueContext>(0);
}

tree::TerminalNode* PostAnvilParser::Attr_defContext::ASSIGN() {
  return getToken(PostAnvilParser::ASSIGN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::Attr_defContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}


size_t PostAnvilParser::Attr_defContext::getRuleIndex() const {
  return PostAnvilParser::RuleAttr_def;
}

void PostAnvilParser::Attr_defContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAttr_def(this);
}

void PostAnvilParser::Attr_defContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAttr_def(this);
}


std::any PostAnvilParser::Attr_defContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitAttr_def(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Attr_defContext* PostAnvilParser::attr_def() {
  Attr_defContext *_localctx = _tracker.createInstance<Attr_defContext>(_ctx, getState());
  enterRule(_localctx, 54, PostAnvilParser::RuleAttr_def);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(466);
    attr_lvalue();
    setState(467);
    match(PostAnvilParser::ASSIGN);
    setState(468);
    expr();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Attr_lvalueContext ------------------------------------------------------------------

PostAnvilParser::Attr_lvalueContext::Attr_lvalueContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t PostAnvilParser::Attr_lvalueContext::getRuleIndex() const {
  return PostAnvilParser::RuleAttr_lvalue;
}

void PostAnvilParser::Attr_lvalueContext::copyFrom(Attr_lvalueContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- InstanceAttrDefContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::InstanceAttrDefContext::SELF() {
  return getToken(PostAnvilParser::SELF, 0);
}

tree::TerminalNode* PostAnvilParser::InstanceAttrDefContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

tree::TerminalNode* PostAnvilParser::InstanceAttrDefContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

PostAnvilParser::InstanceAttrDefContext::InstanceAttrDefContext(Attr_lvalueContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::InstanceAttrDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterInstanceAttrDef(this);
}
void PostAnvilParser::InstanceAttrDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitInstanceAttrDef(this);
}

std::any PostAnvilParser::InstanceAttrDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitInstanceAttrDef(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ClassAttrDefContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::ClassAttrDefContext::STRING() {
  return getToken(PostAnvilParser::STRING, 0);
}

tree::TerminalNode* PostAnvilParser::ClassAttrDefContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

tree::TerminalNode* PostAnvilParser::ClassAttrDefContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

PostAnvilParser::ClassAttrDefContext::ClassAttrDefContext(Attr_lvalueContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::ClassAttrDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClassAttrDef(this);
}
void PostAnvilParser::ClassAttrDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClassAttrDef(this);
}

std::any PostAnvilParser::ClassAttrDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitClassAttrDef(this);
  else
    return visitor->visitChildren(this);
}
PostAnvilParser::Attr_lvalueContext* PostAnvilParser::attr_lvalue() {
  Attr_lvalueContext *_localctx = _tracker.createInstance<Attr_lvalueContext>(_ctx, getState());
  enterRule(_localctx, 56, PostAnvilParser::RuleAttr_lvalue);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(476);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::SELF: {
        _localctx = _tracker.createInstance<PostAnvilParser::InstanceAttrDefContext>(_localctx);
        enterOuterAlt(_localctx, 1);
        setState(470);
        match(PostAnvilParser::SELF);
        setState(471);
        match(PostAnvilParser::DOT);
        setState(472);
        match(PostAnvilParser::IDENTIFIER);
        break;
      }

      case PostAnvilParser::STRING: {
        _localctx = _tracker.createInstance<PostAnvilParser::ClassAttrDefContext>(_localctx);
        enterOuterAlt(_localctx, 2);
        setState(473);
        match(PostAnvilParser::STRING);
        setState(474);
        match(PostAnvilParser::DOT);
        setState(475);
        match(PostAnvilParser::IDENTIFIER);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Typed_paramsContext ------------------------------------------------------------------

PostAnvilParser::Typed_paramsContext::Typed_paramsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<PostAnvilParser::Typed_paramContext *> PostAnvilParser::Typed_paramsContext::typed_param() {
  return getRuleContexts<PostAnvilParser::Typed_paramContext>();
}

PostAnvilParser::Typed_paramContext* PostAnvilParser::Typed_paramsContext::typed_param(size_t i) {
  return getRuleContext<PostAnvilParser::Typed_paramContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Typed_paramsContext::COMMA() {
  return getTokens(PostAnvilParser::COMMA);
}

tree::TerminalNode* PostAnvilParser::Typed_paramsContext::COMMA(size_t i) {
  return getToken(PostAnvilParser::COMMA, i);
}


size_t PostAnvilParser::Typed_paramsContext::getRuleIndex() const {
  return PostAnvilParser::RuleTyped_params;
}

void PostAnvilParser::Typed_paramsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTyped_params(this);
}

void PostAnvilParser::Typed_paramsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTyped_params(this);
}


std::any PostAnvilParser::Typed_paramsContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitTyped_params(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Typed_paramsContext* PostAnvilParser::typed_params() {
  Typed_paramsContext *_localctx = _tracker.createInstance<Typed_paramsContext>(_ctx, getState());
  enterRule(_localctx, 58, PostAnvilParser::RuleTyped_params);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(478);
    typed_param();
    setState(483);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::COMMA) {
      setState(479);
      match(PostAnvilParser::COMMA);
      setState(480);
      typed_param();
      setState(485);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Typed_paramContext ------------------------------------------------------------------

PostAnvilParser::Typed_paramContext::Typed_paramContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Typed_paramContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

PostAnvilParser::TypeContext* PostAnvilParser::Typed_paramContext::type() {
  return getRuleContext<PostAnvilParser::TypeContext>(0);
}


size_t PostAnvilParser::Typed_paramContext::getRuleIndex() const {
  return PostAnvilParser::RuleTyped_param;
}

void PostAnvilParser::Typed_paramContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTyped_param(this);
}

void PostAnvilParser::Typed_paramContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTyped_param(this);
}


std::any PostAnvilParser::Typed_paramContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitTyped_param(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Typed_paramContext* PostAnvilParser::typed_param() {
  Typed_paramContext *_localctx = _tracker.createInstance<Typed_paramContext>(_ctx, getState());
  enterRule(_localctx, 60, PostAnvilParser::RuleTyped_param);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(486);
    antlrcpp::downCast<Typed_paramContext *>(_localctx)->param_name = match(PostAnvilParser::IDENTIFIER);
    setState(487);
    match(PostAnvilParser::T__0);
    setState(488);
    antlrcpp::downCast<Typed_paramContext *>(_localctx)->param_type = type();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StatementContext ------------------------------------------------------------------

PostAnvilParser::StatementContext::StatementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t PostAnvilParser::StatementContext::getRuleIndex() const {
  return PostAnvilParser::RuleStatement;
}

void PostAnvilParser::StatementContext::copyFrom(StatementContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- StmtReturnContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::StmtReturnContext::RETURN() {
  return getToken(PostAnvilParser::RETURN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::StmtReturnContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::StmtReturnContext::StmtReturnContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtReturnContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtReturn(this);
}
void PostAnvilParser::StmtReturnContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtReturn(this);
}

std::any PostAnvilParser::StmtReturnContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtReturn(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtRescoreContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::StmtRescoreContext::KW_RESCORE() {
  return getToken(PostAnvilParser::KW_RESCORE, 0);
}

tree::TerminalNode* PostAnvilParser::StmtRescoreContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::StmtRescoreContext::ASSIGN() {
  return getToken(PostAnvilParser::ASSIGN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::StmtRescoreContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::StmtRescoreContext::StmtRescoreContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtRescoreContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtRescore(this);
}
void PostAnvilParser::StmtRescoreContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtRescore(this);
}

std::any PostAnvilParser::StmtRescoreContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtRescore(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtEmitContext ------------------------------------------------------------------

PostAnvilParser::Emit_boxContext* PostAnvilParser::StmtEmitContext::emit_box() {
  return getRuleContext<PostAnvilParser::Emit_boxContext>(0);
}

PostAnvilParser::StmtEmitContext::StmtEmitContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtEmitContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtEmit(this);
}
void PostAnvilParser::StmtEmitContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtEmit(this);
}

std::any PostAnvilParser::StmtEmitContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtEmit(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtExprContext ------------------------------------------------------------------

PostAnvilParser::ExprContext* PostAnvilParser::StmtExprContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::StmtExprContext::StmtExprContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtExpr(this);
}
void PostAnvilParser::StmtExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtExpr(this);
}

std::any PostAnvilParser::StmtExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtExpr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtVarDefContext ------------------------------------------------------------------

PostAnvilParser::TypeContext* PostAnvilParser::StmtVarDefContext::type() {
  return getRuleContext<PostAnvilParser::TypeContext>(0);
}

tree::TerminalNode* PostAnvilParser::StmtVarDefContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::StmtVarDefContext::ASSIGN() {
  return getToken(PostAnvilParser::ASSIGN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::StmtVarDefContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::StmtVarDefContext::StmtVarDefContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtVarDefContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtVarDef(this);
}
void PostAnvilParser::StmtVarDefContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtVarDef(this);
}

std::any PostAnvilParser::StmtVarDefContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtVarDef(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtLoopControlContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::StmtLoopControlContext::BREAK() {
  return getToken(PostAnvilParser::BREAK, 0);
}

tree::TerminalNode* PostAnvilParser::StmtLoopControlContext::CONTINUE() {
  return getToken(PostAnvilParser::CONTINUE, 0);
}

PostAnvilParser::StmtLoopControlContext::StmtLoopControlContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtLoopControlContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtLoopControl(this);
}
void PostAnvilParser::StmtLoopControlContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtLoopControl(this);
}

std::any PostAnvilParser::StmtLoopControlContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtLoopControl(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtForContext ------------------------------------------------------------------

PostAnvilParser::ForStmtContext* PostAnvilParser::StmtForContext::forStmt() {
  return getRuleContext<PostAnvilParser::ForStmtContext>(0);
}

PostAnvilParser::StmtForContext::StmtForContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtForContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtFor(this);
}
void PostAnvilParser::StmtForContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtFor(this);
}

std::any PostAnvilParser::StmtForContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtFor(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtAssignContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::StmtAssignContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::StmtAssignContext::ASSIGN() {
  return getToken(PostAnvilParser::ASSIGN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::StmtAssignContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::StmtAssignContext::StmtAssignContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtAssignContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtAssign(this);
}
void PostAnvilParser::StmtAssignContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtAssign(this);
}

std::any PostAnvilParser::StmtAssignContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtAssign(this);
  else
    return visitor->visitChildren(this);
}
//----------------- StmtIfContext ------------------------------------------------------------------

PostAnvilParser::IfStmtContext* PostAnvilParser::StmtIfContext::ifStmt() {
  return getRuleContext<PostAnvilParser::IfStmtContext>(0);
}

PostAnvilParser::StmtIfContext::StmtIfContext(StatementContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::StmtIfContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStmtIf(this);
}
void PostAnvilParser::StmtIfContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStmtIf(this);
}

std::any PostAnvilParser::StmtIfContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitStmtIf(this);
  else
    return visitor->visitChildren(this);
}
PostAnvilParser::StatementContext* PostAnvilParser::statement() {
  StatementContext *_localctx = _tracker.createInstance<StatementContext>(_ctx, getState());
  enterRule(_localctx, 62, PostAnvilParser::RuleStatement);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(509);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 56, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtVarDefContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(490);
      type();
      setState(491);
      match(PostAnvilParser::IDENTIFIER);
      setState(492);
      match(PostAnvilParser::ASSIGN);
      setState(493);
      expr();
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtAssignContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(495);
      match(PostAnvilParser::IDENTIFIER);
      setState(496);
      match(PostAnvilParser::ASSIGN);
      setState(497);
      expr();
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtIfContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(498);
      ifStmt();
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtForContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(499);
      forStmt();
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtExprContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(500);
      expr();
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtReturnContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(501);
      match(PostAnvilParser::RETURN);
      setState(502);
      expr();
      break;
    }

    case 7: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtRescoreContext>(_localctx);
      enterOuterAlt(_localctx, 7);
      setState(503);
      match(PostAnvilParser::KW_RESCORE);
      setState(504);
      match(PostAnvilParser::IDENTIFIER);
      setState(505);
      match(PostAnvilParser::ASSIGN);
      setState(506);
      expr();
      break;
    }

    case 8: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtEmitContext>(_localctx);
      enterOuterAlt(_localctx, 8);
      setState(507);
      emit_box();
      break;
    }

    case 9: {
      _localctx = _tracker.createInstance<PostAnvilParser::StmtLoopControlContext>(_localctx);
      enterOuterAlt(_localctx, 9);
      setState(508);
      _la = _input->LA(1);
      if (!(_la == PostAnvilParser::BREAK

      || _la == PostAnvilParser::CONTINUE)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- IfStmtContext ------------------------------------------------------------------

PostAnvilParser::IfStmtContext::IfStmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::IfBranchContext* PostAnvilParser::IfStmtContext::ifBranch() {
  return getRuleContext<PostAnvilParser::IfBranchContext>(0);
}

std::vector<PostAnvilParser::ElifBranchContext *> PostAnvilParser::IfStmtContext::elifBranch() {
  return getRuleContexts<PostAnvilParser::ElifBranchContext>();
}

PostAnvilParser::ElifBranchContext* PostAnvilParser::IfStmtContext::elifBranch(size_t i) {
  return getRuleContext<PostAnvilParser::ElifBranchContext>(i);
}

PostAnvilParser::ElseBranchContext* PostAnvilParser::IfStmtContext::elseBranch() {
  return getRuleContext<PostAnvilParser::ElseBranchContext>(0);
}

std::vector<PostAnvilParser::NewlinesContext *> PostAnvilParser::IfStmtContext::newlines() {
  return getRuleContexts<PostAnvilParser::NewlinesContext>();
}

PostAnvilParser::NewlinesContext* PostAnvilParser::IfStmtContext::newlines(size_t i) {
  return getRuleContext<PostAnvilParser::NewlinesContext>(i);
}


size_t PostAnvilParser::IfStmtContext::getRuleIndex() const {
  return PostAnvilParser::RuleIfStmt;
}

void PostAnvilParser::IfStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIfStmt(this);
}

void PostAnvilParser::IfStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIfStmt(this);
}


std::any PostAnvilParser::IfStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitIfStmt(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::IfStmtContext* PostAnvilParser::ifStmt() {
  IfStmtContext *_localctx = _tracker.createInstance<IfStmtContext>(_ctx, getState());
  enterRule(_localctx, 64, PostAnvilParser::RuleIfStmt);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(511);
    ifBranch();
    setState(518);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 58, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        setState(513);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == PostAnvilParser::NEWLINE) {
          setState(512);
          newlines();
        }
        setState(515);
        elifBranch(); 
      }
      setState(520);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 58, _ctx);
    }
    setState(525);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 60, _ctx)) {
    case 1: {
      setState(522);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == PostAnvilParser::NEWLINE) {
        setState(521);
        newlines();
      }
      setState(524);
      elseBranch();
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- IfBranchContext ------------------------------------------------------------------

PostAnvilParser::IfBranchContext::IfBranchContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::IfBranchContext::IF() {
  return getToken(PostAnvilParser::IF, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::IfBranchContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::IfBranchContext::stmt_block() {
  return getRuleContext<PostAnvilParser::Stmt_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::IfBranchContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::IfBranchContext::getRuleIndex() const {
  return PostAnvilParser::RuleIfBranch;
}

void PostAnvilParser::IfBranchContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIfBranch(this);
}

void PostAnvilParser::IfBranchContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIfBranch(this);
}


std::any PostAnvilParser::IfBranchContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitIfBranch(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::IfBranchContext* PostAnvilParser::ifBranch() {
  IfBranchContext *_localctx = _tracker.createInstance<IfBranchContext>(_ctx, getState());
  enterRule(_localctx, 66, PostAnvilParser::RuleIfBranch);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(527);
    match(PostAnvilParser::IF);
    setState(528);
    expr();
    setState(530);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(529);
      newlines();
    }
    setState(532);
    stmt_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ElifBranchContext ------------------------------------------------------------------

PostAnvilParser::ElifBranchContext::ElifBranchContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::ElifBranchContext::ELIF() {
  return getToken(PostAnvilParser::ELIF, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::ElifBranchContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::ElifBranchContext::stmt_block() {
  return getRuleContext<PostAnvilParser::Stmt_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::ElifBranchContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::ElifBranchContext::getRuleIndex() const {
  return PostAnvilParser::RuleElifBranch;
}

void PostAnvilParser::ElifBranchContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterElifBranch(this);
}

void PostAnvilParser::ElifBranchContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitElifBranch(this);
}


std::any PostAnvilParser::ElifBranchContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitElifBranch(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ElifBranchContext* PostAnvilParser::elifBranch() {
  ElifBranchContext *_localctx = _tracker.createInstance<ElifBranchContext>(_ctx, getState());
  enterRule(_localctx, 68, PostAnvilParser::RuleElifBranch);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(534);
    match(PostAnvilParser::ELIF);
    setState(535);
    expr();
    setState(537);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(536);
      newlines();
    }
    setState(539);
    stmt_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ElseBranchContext ------------------------------------------------------------------

PostAnvilParser::ElseBranchContext::ElseBranchContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::ElseBranchContext::ELSE() {
  return getToken(PostAnvilParser::ELSE, 0);
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::ElseBranchContext::stmt_block() {
  return getRuleContext<PostAnvilParser::Stmt_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::ElseBranchContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::ElseBranchContext::getRuleIndex() const {
  return PostAnvilParser::RuleElseBranch;
}

void PostAnvilParser::ElseBranchContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterElseBranch(this);
}

void PostAnvilParser::ElseBranchContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitElseBranch(this);
}


std::any PostAnvilParser::ElseBranchContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitElseBranch(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ElseBranchContext* PostAnvilParser::elseBranch() {
  ElseBranchContext *_localctx = _tracker.createInstance<ElseBranchContext>(_ctx, getState());
  enterRule(_localctx, 70, PostAnvilParser::RuleElseBranch);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(541);
    match(PostAnvilParser::ELSE);
    setState(543);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(542);
      newlines();
    }
    setState(545);
    stmt_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ForStmtContext ------------------------------------------------------------------

PostAnvilParser::ForStmtContext::ForStmtContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::ForStmtContext::FOR() {
  return getToken(PostAnvilParser::FOR, 0);
}

tree::TerminalNode* PostAnvilParser::ForStmtContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::ForStmtContext::IN() {
  return getToken(PostAnvilParser::IN, 0);
}

PostAnvilParser::For_sourceContext* PostAnvilParser::ForStmtContext::for_source() {
  return getRuleContext<PostAnvilParser::For_sourceContext>(0);
}

PostAnvilParser::Stmt_blockContext* PostAnvilParser::ForStmtContext::stmt_block() {
  return getRuleContext<PostAnvilParser::Stmt_blockContext>(0);
}

PostAnvilParser::NewlinesContext* PostAnvilParser::ForStmtContext::newlines() {
  return getRuleContext<PostAnvilParser::NewlinesContext>(0);
}


size_t PostAnvilParser::ForStmtContext::getRuleIndex() const {
  return PostAnvilParser::RuleForStmt;
}

void PostAnvilParser::ForStmtContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterForStmt(this);
}

void PostAnvilParser::ForStmtContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitForStmt(this);
}


std::any PostAnvilParser::ForStmtContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitForStmt(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ForStmtContext* PostAnvilParser::forStmt() {
  ForStmtContext *_localctx = _tracker.createInstance<ForStmtContext>(_ctx, getState());
  enterRule(_localctx, 72, PostAnvilParser::RuleForStmt);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(547);
    match(PostAnvilParser::FOR);
    setState(548);
    match(PostAnvilParser::IDENTIFIER);
    setState(549);
    match(PostAnvilParser::IN);
    setState(550);
    for_source();
    setState(552);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == PostAnvilParser::NEWLINE) {
      setState(551);
      newlines();
    }
    setState(554);
    stmt_block();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sort_keyContext ------------------------------------------------------------------

PostAnvilParser::Sort_keyContext::Sort_keyContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::ExprContext* PostAnvilParser::Sort_keyContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::DirectionContext* PostAnvilParser::Sort_keyContext::direction() {
  return getRuleContext<PostAnvilParser::DirectionContext>(0);
}


size_t PostAnvilParser::Sort_keyContext::getRuleIndex() const {
  return PostAnvilParser::RuleSort_key;
}

void PostAnvilParser::Sort_keyContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSort_key(this);
}

void PostAnvilParser::Sort_keyContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSort_key(this);
}


std::any PostAnvilParser::Sort_keyContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitSort_key(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Sort_keyContext* PostAnvilParser::sort_key() {
  Sort_keyContext *_localctx = _tracker.createInstance<Sort_keyContext>(_ctx, getState());
  enterRule(_localctx, 74, PostAnvilParser::RuleSort_key);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(556);
    expr();
    setState(557);
    direction();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DirectionContext ------------------------------------------------------------------

PostAnvilParser::DirectionContext::DirectionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::DirectionContext::ASC() {
  return getToken(PostAnvilParser::ASC, 0);
}

tree::TerminalNode* PostAnvilParser::DirectionContext::DESC() {
  return getToken(PostAnvilParser::DESC, 0);
}


size_t PostAnvilParser::DirectionContext::getRuleIndex() const {
  return PostAnvilParser::RuleDirection;
}

void PostAnvilParser::DirectionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDirection(this);
}

void PostAnvilParser::DirectionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDirection(this);
}


std::any PostAnvilParser::DirectionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitDirection(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::DirectionContext* PostAnvilParser::direction() {
  DirectionContext *_localctx = _tracker.createInstance<DirectionContext>(_ctx, getState());
  enterRule(_localctx, 76, PostAnvilParser::RuleDirection);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(559);
    _la = _input->LA(1);
    if (!(_la == PostAnvilParser::ASC

    || _la == PostAnvilParser::DESC)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Class_exprContext ------------------------------------------------------------------

PostAnvilParser::Class_exprContext::Class_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Class_exprContext::STRING() {
  return getToken(PostAnvilParser::STRING, 0);
}

tree::TerminalNode* PostAnvilParser::Class_exprContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::Class_exprContext::ALL_INST() {
  return getToken(PostAnvilParser::ALL_INST, 0);
}


size_t PostAnvilParser::Class_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleClass_expr;
}

void PostAnvilParser::Class_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClass_expr(this);
}

void PostAnvilParser::Class_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClass_expr(this);
}


std::any PostAnvilParser::Class_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitClass_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Class_exprContext* PostAnvilParser::class_expr() {
  Class_exprContext *_localctx = _tracker.createInstance<Class_exprContext>(_ctx, getState());
  enterRule(_localctx, 78, PostAnvilParser::RuleClass_expr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(561);
    _la = _input->LA(1);
    if (!(((((_la - 37) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 37)) & 6442450945) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Class_selectorContext ------------------------------------------------------------------

PostAnvilParser::Class_selectorContext::Class_selectorContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<PostAnvilParser::Class_exprContext *> PostAnvilParser::Class_selectorContext::class_expr() {
  return getRuleContexts<PostAnvilParser::Class_exprContext>();
}

PostAnvilParser::Class_exprContext* PostAnvilParser::Class_selectorContext::class_expr(size_t i) {
  return getRuleContext<PostAnvilParser::Class_exprContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Class_selectorContext::COMMA() {
  return getTokens(PostAnvilParser::COMMA);
}

tree::TerminalNode* PostAnvilParser::Class_selectorContext::COMMA(size_t i) {
  return getToken(PostAnvilParser::COMMA, i);
}

PostAnvilParser::Class_groupContext* PostAnvilParser::Class_selectorContext::class_group() {
  return getRuleContext<PostAnvilParser::Class_groupContext>(0);
}


size_t PostAnvilParser::Class_selectorContext::getRuleIndex() const {
  return PostAnvilParser::RuleClass_selector;
}

void PostAnvilParser::Class_selectorContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClass_selector(this);
}

void PostAnvilParser::Class_selectorContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClass_selector(this);
}


std::any PostAnvilParser::Class_selectorContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitClass_selector(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Class_selectorContext* PostAnvilParser::class_selector() {
  Class_selectorContext *_localctx = _tracker.createInstance<Class_selectorContext>(_ctx, getState());
  enterRule(_localctx, 80, PostAnvilParser::RuleClass_selector);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(572);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::ALL_INST:
      case PostAnvilParser::STRING:
      case PostAnvilParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 1);
        setState(563);
        class_expr();
        setState(568);
        _errHandler->sync(this);
        _la = _input->LA(1);
        while (_la == PostAnvilParser::COMMA) {
          setState(564);
          match(PostAnvilParser::COMMA);
          setState(565);
          class_expr();
          setState(570);
          _errHandler->sync(this);
          _la = _input->LA(1);
        }
        break;
      }

      case PostAnvilParser::AT: {
        enterOuterAlt(_localctx, 2);
        setState(571);
        class_group();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Class_groupContext ------------------------------------------------------------------

PostAnvilParser::Class_groupContext::Class_groupContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Class_groupContext::AT() {
  return getToken(PostAnvilParser::AT, 0);
}

tree::TerminalNode* PostAnvilParser::Class_groupContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}


size_t PostAnvilParser::Class_groupContext::getRuleIndex() const {
  return PostAnvilParser::RuleClass_group;
}

void PostAnvilParser::Class_groupContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClass_group(this);
}

void PostAnvilParser::Class_groupContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClass_group(this);
}


std::any PostAnvilParser::Class_groupContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitClass_group(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Class_groupContext* PostAnvilParser::class_group() {
  Class_groupContext *_localctx = _tracker.createInstance<Class_groupContext>(_ctx, getState());
  enterRule(_localctx, 82, PostAnvilParser::RuleClass_group);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(574);
    match(PostAnvilParser::AT);
    setState(575);
    match(PostAnvilParser::IDENTIFIER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- For_sourceContext ------------------------------------------------------------------

PostAnvilParser::For_sourceContext::For_sourceContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::For_sourceContext::KW_HISTORY() {
  return getToken(PostAnvilParser::KW_HISTORY, 0);
}

tree::TerminalNode* PostAnvilParser::For_sourceContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

tree::TerminalNode* PostAnvilParser::For_sourceContext::COMMA() {
  return getToken(PostAnvilParser::COMMA, 0);
}

tree::TerminalNode* PostAnvilParser::For_sourceContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

tree::TerminalNode* PostAnvilParser::For_sourceContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::For_sourceContext::NUMBER() {
  return getToken(PostAnvilParser::NUMBER, 0);
}

tree::TerminalNode* PostAnvilParser::For_sourceContext::ALL_INST() {
  return getToken(PostAnvilParser::ALL_INST, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::For_sourceContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

PostAnvilParser::Class_groupContext* PostAnvilParser::For_sourceContext::class_group() {
  return getRuleContext<PostAnvilParser::Class_groupContext>(0);
}


size_t PostAnvilParser::For_sourceContext::getRuleIndex() const {
  return PostAnvilParser::RuleFor_source;
}

void PostAnvilParser::For_sourceContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFor_source(this);
}

void PostAnvilParser::For_sourceContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFor_source(this);
}


std::any PostAnvilParser::For_sourceContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitFor_source(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::For_sourceContext* PostAnvilParser::for_source() {
  For_sourceContext *_localctx = _tracker.createInstance<For_sourceContext>(_ctx, getState());
  enterRule(_localctx, 84, PostAnvilParser::RuleFor_source);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(586);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::KW_HISTORY: {
        enterOuterAlt(_localctx, 1);
        setState(577);
        match(PostAnvilParser::KW_HISTORY);
        setState(578);
        match(PostAnvilParser::LPAREN);
        setState(579);
        antlrcpp::downCast<For_sourceContext *>(_localctx)->history = match(PostAnvilParser::IDENTIFIER);
        setState(580);
        match(PostAnvilParser::COMMA);
        setState(581);
        antlrcpp::downCast<For_sourceContext *>(_localctx)->offset = match(PostAnvilParser::NUMBER);
        setState(582);
        match(PostAnvilParser::RPAREN);
        break;
      }

      case PostAnvilParser::ALL_INST: {
        enterOuterAlt(_localctx, 2);
        setState(583);
        match(PostAnvilParser::ALL_INST);
        break;
      }

      case PostAnvilParser::NOT:
      case PostAnvilParser::BOOL_LIT:
      case PostAnvilParser::SELF:
      case PostAnvilParser::MINUS:
      case PostAnvilParser::LPAREN:
      case PostAnvilParser::NUMBER:
      case PostAnvilParser::STRING:
      case PostAnvilParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 3);
        setState(584);
        expr();
        break;
      }

      case PostAnvilParser::AT: {
        enterOuterAlt(_localctx, 4);
        setState(585);
        class_group();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Bool_exprContext ------------------------------------------------------------------

PostAnvilParser::Bool_exprContext::Bool_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::Or_exprContext* PostAnvilParser::Bool_exprContext::or_expr() {
  return getRuleContext<PostAnvilParser::Or_exprContext>(0);
}


size_t PostAnvilParser::Bool_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleBool_expr;
}

void PostAnvilParser::Bool_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterBool_expr(this);
}

void PostAnvilParser::Bool_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitBool_expr(this);
}


std::any PostAnvilParser::Bool_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitBool_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Bool_exprContext* PostAnvilParser::bool_expr() {
  Bool_exprContext *_localctx = _tracker.createInstance<Bool_exprContext>(_ctx, getState());
  enterRule(_localctx, 86, PostAnvilParser::RuleBool_expr);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(588);
    or_expr();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExprContext ------------------------------------------------------------------

PostAnvilParser::ExprContext::ExprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

PostAnvilParser::Or_exprContext* PostAnvilParser::ExprContext::or_expr() {
  return getRuleContext<PostAnvilParser::Or_exprContext>(0);
}


size_t PostAnvilParser::ExprContext::getRuleIndex() const {
  return PostAnvilParser::RuleExpr;
}

void PostAnvilParser::ExprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExpr(this);
}

void PostAnvilParser::ExprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExpr(this);
}


std::any PostAnvilParser::ExprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitExpr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::ExprContext* PostAnvilParser::expr() {
  ExprContext *_localctx = _tracker.createInstance<ExprContext>(_ctx, getState());
  enterRule(_localctx, 88, PostAnvilParser::RuleExpr);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(590);
    or_expr();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Or_exprContext ------------------------------------------------------------------

PostAnvilParser::Or_exprContext::Or_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<PostAnvilParser::And_exprContext *> PostAnvilParser::Or_exprContext::and_expr() {
  return getRuleContexts<PostAnvilParser::And_exprContext>();
}

PostAnvilParser::And_exprContext* PostAnvilParser::Or_exprContext::and_expr(size_t i) {
  return getRuleContext<PostAnvilParser::And_exprContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Or_exprContext::OR() {
  return getTokens(PostAnvilParser::OR);
}

tree::TerminalNode* PostAnvilParser::Or_exprContext::OR(size_t i) {
  return getToken(PostAnvilParser::OR, i);
}


size_t PostAnvilParser::Or_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleOr_expr;
}

void PostAnvilParser::Or_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterOr_expr(this);
}

void PostAnvilParser::Or_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitOr_expr(this);
}


std::any PostAnvilParser::Or_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitOr_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Or_exprContext* PostAnvilParser::or_expr() {
  Or_exprContext *_localctx = _tracker.createInstance<Or_exprContext>(_ctx, getState());
  enterRule(_localctx, 90, PostAnvilParser::RuleOr_expr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(592);
    and_expr();
    setState(597);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::OR) {
      setState(593);
      match(PostAnvilParser::OR);
      setState(594);
      and_expr();
      setState(599);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- And_exprContext ------------------------------------------------------------------

PostAnvilParser::And_exprContext::And_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<PostAnvilParser::Not_exprContext *> PostAnvilParser::And_exprContext::not_expr() {
  return getRuleContexts<PostAnvilParser::Not_exprContext>();
}

PostAnvilParser::Not_exprContext* PostAnvilParser::And_exprContext::not_expr(size_t i) {
  return getRuleContext<PostAnvilParser::Not_exprContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::And_exprContext::AND() {
  return getTokens(PostAnvilParser::AND);
}

tree::TerminalNode* PostAnvilParser::And_exprContext::AND(size_t i) {
  return getToken(PostAnvilParser::AND, i);
}


size_t PostAnvilParser::And_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleAnd_expr;
}

void PostAnvilParser::And_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnd_expr(this);
}

void PostAnvilParser::And_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnd_expr(this);
}


std::any PostAnvilParser::And_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitAnd_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::And_exprContext* PostAnvilParser::and_expr() {
  And_exprContext *_localctx = _tracker.createInstance<And_exprContext>(_ctx, getState());
  enterRule(_localctx, 92, PostAnvilParser::RuleAnd_expr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(600);
    not_expr();
    setState(605);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::AND) {
      setState(601);
      match(PostAnvilParser::AND);
      setState(602);
      not_expr();
      setState(607);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Not_exprContext ------------------------------------------------------------------

PostAnvilParser::Not_exprContext::Not_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Not_exprContext::NOT() {
  return getToken(PostAnvilParser::NOT, 0);
}

PostAnvilParser::Not_exprContext* PostAnvilParser::Not_exprContext::not_expr() {
  return getRuleContext<PostAnvilParser::Not_exprContext>(0);
}

PostAnvilParser::Cmp_exprContext* PostAnvilParser::Not_exprContext::cmp_expr() {
  return getRuleContext<PostAnvilParser::Cmp_exprContext>(0);
}


size_t PostAnvilParser::Not_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleNot_expr;
}

void PostAnvilParser::Not_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNot_expr(this);
}

void PostAnvilParser::Not_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNot_expr(this);
}


std::any PostAnvilParser::Not_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitNot_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Not_exprContext* PostAnvilParser::not_expr() {
  Not_exprContext *_localctx = _tracker.createInstance<Not_exprContext>(_ctx, getState());
  enterRule(_localctx, 94, PostAnvilParser::RuleNot_expr);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(611);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::NOT: {
        enterOuterAlt(_localctx, 1);
        setState(608);
        match(PostAnvilParser::NOT);
        setState(609);
        not_expr();
        break;
      }

      case PostAnvilParser::BOOL_LIT:
      case PostAnvilParser::SELF:
      case PostAnvilParser::MINUS:
      case PostAnvilParser::LPAREN:
      case PostAnvilParser::NUMBER:
      case PostAnvilParser::STRING:
      case PostAnvilParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 2);
        setState(610);
        cmp_expr();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Cmp_exprContext ------------------------------------------------------------------

PostAnvilParser::Cmp_exprContext::Cmp_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<PostAnvilParser::Add_exprContext *> PostAnvilParser::Cmp_exprContext::add_expr() {
  return getRuleContexts<PostAnvilParser::Add_exprContext>();
}

PostAnvilParser::Add_exprContext* PostAnvilParser::Cmp_exprContext::add_expr(size_t i) {
  return getRuleContext<PostAnvilParser::Add_exprContext>(i);
}

PostAnvilParser::Comp_opContext* PostAnvilParser::Cmp_exprContext::comp_op() {
  return getRuleContext<PostAnvilParser::Comp_opContext>(0);
}


size_t PostAnvilParser::Cmp_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleCmp_expr;
}

void PostAnvilParser::Cmp_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCmp_expr(this);
}

void PostAnvilParser::Cmp_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCmp_expr(this);
}


std::any PostAnvilParser::Cmp_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitCmp_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Cmp_exprContext* PostAnvilParser::cmp_expr() {
  Cmp_exprContext *_localctx = _tracker.createInstance<Cmp_exprContext>(_ctx, getState());
  enterRule(_localctx, 96, PostAnvilParser::RuleCmp_expr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(613);
    add_expr();
    setState(617);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 2269814212194729984) != 0)) {
      setState(614);
      comp_op();
      setState(615);
      add_expr();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Add_exprContext ------------------------------------------------------------------

PostAnvilParser::Add_exprContext::Add_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<PostAnvilParser::Mul_exprContext *> PostAnvilParser::Add_exprContext::mul_expr() {
  return getRuleContexts<PostAnvilParser::Mul_exprContext>();
}

PostAnvilParser::Mul_exprContext* PostAnvilParser::Add_exprContext::mul_expr(size_t i) {
  return getRuleContext<PostAnvilParser::Mul_exprContext>(i);
}

std::vector<PostAnvilParser::Add_opContext *> PostAnvilParser::Add_exprContext::add_op() {
  return getRuleContexts<PostAnvilParser::Add_opContext>();
}

PostAnvilParser::Add_opContext* PostAnvilParser::Add_exprContext::add_op(size_t i) {
  return getRuleContext<PostAnvilParser::Add_opContext>(i);
}


size_t PostAnvilParser::Add_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleAdd_expr;
}

void PostAnvilParser::Add_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAdd_expr(this);
}

void PostAnvilParser::Add_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAdd_expr(this);
}


std::any PostAnvilParser::Add_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitAdd_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Add_exprContext* PostAnvilParser::add_expr() {
  Add_exprContext *_localctx = _tracker.createInstance<Add_exprContext>(_ctx, getState());
  enterRule(_localctx, 98, PostAnvilParser::RuleAdd_expr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(619);
    mul_expr();
    setState(625);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::PLUS

    || _la == PostAnvilParser::MINUS) {
      setState(620);
      add_op();
      setState(621);
      mul_expr();
      setState(627);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Mul_exprContext ------------------------------------------------------------------

PostAnvilParser::Mul_exprContext::Mul_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<PostAnvilParser::Unary_exprContext *> PostAnvilParser::Mul_exprContext::unary_expr() {
  return getRuleContexts<PostAnvilParser::Unary_exprContext>();
}

PostAnvilParser::Unary_exprContext* PostAnvilParser::Mul_exprContext::unary_expr(size_t i) {
  return getRuleContext<PostAnvilParser::Unary_exprContext>(i);
}

std::vector<PostAnvilParser::Mul_opContext *> PostAnvilParser::Mul_exprContext::mul_op() {
  return getRuleContexts<PostAnvilParser::Mul_opContext>();
}

PostAnvilParser::Mul_opContext* PostAnvilParser::Mul_exprContext::mul_op(size_t i) {
  return getRuleContext<PostAnvilParser::Mul_opContext>(i);
}


size_t PostAnvilParser::Mul_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleMul_expr;
}

void PostAnvilParser::Mul_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMul_expr(this);
}

void PostAnvilParser::Mul_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMul_expr(this);
}


std::any PostAnvilParser::Mul_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitMul_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Mul_exprContext* PostAnvilParser::mul_expr() {
  Mul_exprContext *_localctx = _tracker.createInstance<Mul_exprContext>(_ctx, getState());
  enterRule(_localctx, 100, PostAnvilParser::RuleMul_expr);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(628);
    unary_expr();
    setState(634);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == PostAnvilParser::STAR

    || _la == PostAnvilParser::SLASH) {
      setState(629);
      mul_op();
      setState(630);
      unary_expr();
      setState(636);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Unary_exprContext ------------------------------------------------------------------

PostAnvilParser::Unary_exprContext::Unary_exprContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Unary_exprContext::MINUS() {
  return getToken(PostAnvilParser::MINUS, 0);
}

PostAnvilParser::Unary_exprContext* PostAnvilParser::Unary_exprContext::unary_expr() {
  return getRuleContext<PostAnvilParser::Unary_exprContext>(0);
}

PostAnvilParser::PrimaryContext* PostAnvilParser::Unary_exprContext::primary() {
  return getRuleContext<PostAnvilParser::PrimaryContext>(0);
}


size_t PostAnvilParser::Unary_exprContext::getRuleIndex() const {
  return PostAnvilParser::RuleUnary_expr;
}

void PostAnvilParser::Unary_exprContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterUnary_expr(this);
}

void PostAnvilParser::Unary_exprContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitUnary_expr(this);
}


std::any PostAnvilParser::Unary_exprContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitUnary_expr(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Unary_exprContext* PostAnvilParser::unary_expr() {
  Unary_exprContext *_localctx = _tracker.createInstance<Unary_exprContext>(_ctx, getState());
  enterRule(_localctx, 102, PostAnvilParser::RuleUnary_expr);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(640);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case PostAnvilParser::MINUS: {
        enterOuterAlt(_localctx, 1);
        setState(637);
        match(PostAnvilParser::MINUS);
        setState(638);
        unary_expr();
        break;
      }

      case PostAnvilParser::BOOL_LIT:
      case PostAnvilParser::SELF:
      case PostAnvilParser::LPAREN:
      case PostAnvilParser::NUMBER:
      case PostAnvilParser::STRING:
      case PostAnvilParser::IDENTIFIER: {
        enterOuterAlt(_localctx, 2);
        setState(639);
        primary();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PrimaryContext ------------------------------------------------------------------

PostAnvilParser::PrimaryContext::PrimaryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::PrimaryContext::NUMBER() {
  return getToken(PostAnvilParser::NUMBER, 0);
}

tree::TerminalNode* PostAnvilParser::PrimaryContext::STRING() {
  return getToken(PostAnvilParser::STRING, 0);
}

tree::TerminalNode* PostAnvilParser::PrimaryContext::BOOL_LIT() {
  return getToken(PostAnvilParser::BOOL_LIT, 0);
}

tree::TerminalNode* PostAnvilParser::PrimaryContext::SELF() {
  return getToken(PostAnvilParser::SELF, 0);
}

PostAnvilParser::Func_callContext* PostAnvilParser::PrimaryContext::func_call() {
  return getRuleContext<PostAnvilParser::Func_callContext>(0);
}

PostAnvilParser::AttributeContext* PostAnvilParser::PrimaryContext::attribute() {
  return getRuleContext<PostAnvilParser::AttributeContext>(0);
}

tree::TerminalNode* PostAnvilParser::PrimaryContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::PrimaryContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

tree::TerminalNode* PostAnvilParser::PrimaryContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

tree::TerminalNode* PostAnvilParser::PrimaryContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}


size_t PostAnvilParser::PrimaryContext::getRuleIndex() const {
  return PostAnvilParser::RulePrimary;
}

void PostAnvilParser::PrimaryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPrimary(this);
}

void PostAnvilParser::PrimaryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPrimary(this);
}


std::any PostAnvilParser::PrimaryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitPrimary(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::PrimaryContext* PostAnvilParser::primary() {
  PrimaryContext *_localctx = _tracker.createInstance<PrimaryContext>(_ctx, getState());
  enterRule(_localctx, 104, PostAnvilParser::RulePrimary);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(653);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 75, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(642);
      match(PostAnvilParser::NUMBER);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(643);
      match(PostAnvilParser::STRING);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(644);
      match(PostAnvilParser::BOOL_LIT);
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(645);
      match(PostAnvilParser::SELF);
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(646);
      func_call();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(647);
      attribute();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(648);
      match(PostAnvilParser::LPAREN);
      setState(649);
      expr();
      setState(650);
      match(PostAnvilParser::RPAREN);
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(652);
      match(PostAnvilParser::IDENTIFIER);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Func_callContext ------------------------------------------------------------------

PostAnvilParser::Func_callContext::Func_callContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Func_callContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::Func_callContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

tree::TerminalNode* PostAnvilParser::Func_callContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

std::vector<PostAnvilParser::ExprContext *> PostAnvilParser::Func_callContext::expr() {
  return getRuleContexts<PostAnvilParser::ExprContext>();
}

PostAnvilParser::ExprContext* PostAnvilParser::Func_callContext::expr(size_t i) {
  return getRuleContext<PostAnvilParser::ExprContext>(i);
}

std::vector<tree::TerminalNode *> PostAnvilParser::Func_callContext::COMMA() {
  return getTokens(PostAnvilParser::COMMA);
}

tree::TerminalNode* PostAnvilParser::Func_callContext::COMMA(size_t i) {
  return getToken(PostAnvilParser::COMMA, i);
}


size_t PostAnvilParser::Func_callContext::getRuleIndex() const {
  return PostAnvilParser::RuleFunc_call;
}

void PostAnvilParser::Func_callContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFunc_call(this);
}

void PostAnvilParser::Func_callContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFunc_call(this);
}


std::any PostAnvilParser::Func_callContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitFunc_call(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Func_callContext* PostAnvilParser::func_call() {
  Func_callContext *_localctx = _tracker.createInstance<Func_callContext>(_ctx, getState());
  enterRule(_localctx, 106, PostAnvilParser::RuleFunc_call);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(655);
    match(PostAnvilParser::IDENTIFIER);
    setState(656);
    match(PostAnvilParser::LPAREN);
    setState(665);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 29) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 29)) & 1932743671815) != 0)) {
      setState(657);
      expr();
      setState(662);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == PostAnvilParser::COMMA) {
        setState(658);
        match(PostAnvilParser::COMMA);
        setState(659);
        expr();
        setState(664);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
    }
    setState(667);
    match(PostAnvilParser::RPAREN);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AttributeContext ------------------------------------------------------------------

PostAnvilParser::AttributeContext::AttributeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t PostAnvilParser::AttributeContext::getRuleIndex() const {
  return PostAnvilParser::RuleAttribute;
}

void PostAnvilParser::AttributeContext::copyFrom(AttributeContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- DynamicInstanceAttrContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::DynamicInstanceAttrContext::SELF() {
  return getToken(PostAnvilParser::SELF, 0);
}

tree::TerminalNode* PostAnvilParser::DynamicInstanceAttrContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

tree::TerminalNode* PostAnvilParser::DynamicInstanceAttrContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::DynamicInstanceAttrContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

tree::TerminalNode* PostAnvilParser::DynamicInstanceAttrContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

PostAnvilParser::DynamicInstanceAttrContext::DynamicInstanceAttrContext(AttributeContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::DynamicInstanceAttrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDynamicInstanceAttr(this);
}
void PostAnvilParser::DynamicInstanceAttrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDynamicInstanceAttr(this);
}

std::any PostAnvilParser::DynamicInstanceAttrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitDynamicInstanceAttr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- DynamicClassAttrContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::DynamicClassAttrContext::STRING() {
  return getToken(PostAnvilParser::STRING, 0);
}

tree::TerminalNode* PostAnvilParser::DynamicClassAttrContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

tree::TerminalNode* PostAnvilParser::DynamicClassAttrContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::DynamicClassAttrContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

tree::TerminalNode* PostAnvilParser::DynamicClassAttrContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

PostAnvilParser::DynamicClassAttrContext::DynamicClassAttrContext(AttributeContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::DynamicClassAttrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDynamicClassAttr(this);
}
void PostAnvilParser::DynamicClassAttrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDynamicClassAttr(this);
}

std::any PostAnvilParser::DynamicClassAttrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitDynamicClassAttr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- DynamicVarAttrContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::DynamicVarAttrContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

tree::TerminalNode* PostAnvilParser::DynamicVarAttrContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

tree::TerminalNode* PostAnvilParser::DynamicVarAttrContext::LPAREN() {
  return getToken(PostAnvilParser::LPAREN, 0);
}

PostAnvilParser::ExprContext* PostAnvilParser::DynamicVarAttrContext::expr() {
  return getRuleContext<PostAnvilParser::ExprContext>(0);
}

tree::TerminalNode* PostAnvilParser::DynamicVarAttrContext::RPAREN() {
  return getToken(PostAnvilParser::RPAREN, 0);
}

PostAnvilParser::DynamicVarAttrContext::DynamicVarAttrContext(AttributeContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::DynamicVarAttrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDynamicVarAttr(this);
}
void PostAnvilParser::DynamicVarAttrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDynamicVarAttr(this);
}

std::any PostAnvilParser::DynamicVarAttrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitDynamicVarAttr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- InstanceAttrContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::InstanceAttrContext::SELF() {
  return getToken(PostAnvilParser::SELF, 0);
}

tree::TerminalNode* PostAnvilParser::InstanceAttrContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

tree::TerminalNode* PostAnvilParser::InstanceAttrContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

PostAnvilParser::InstanceAttrContext::InstanceAttrContext(AttributeContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::InstanceAttrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterInstanceAttr(this);
}
void PostAnvilParser::InstanceAttrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitInstanceAttr(this);
}

std::any PostAnvilParser::InstanceAttrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitInstanceAttr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ClassAttrContext ------------------------------------------------------------------

tree::TerminalNode* PostAnvilParser::ClassAttrContext::STRING() {
  return getToken(PostAnvilParser::STRING, 0);
}

tree::TerminalNode* PostAnvilParser::ClassAttrContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

tree::TerminalNode* PostAnvilParser::ClassAttrContext::IDENTIFIER() {
  return getToken(PostAnvilParser::IDENTIFIER, 0);
}

PostAnvilParser::ClassAttrContext::ClassAttrContext(AttributeContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::ClassAttrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterClassAttr(this);
}
void PostAnvilParser::ClassAttrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitClassAttr(this);
}

std::any PostAnvilParser::ClassAttrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitClassAttr(this);
  else
    return visitor->visitChildren(this);
}
//----------------- VarInstanceAttrContext ------------------------------------------------------------------

std::vector<tree::TerminalNode *> PostAnvilParser::VarInstanceAttrContext::IDENTIFIER() {
  return getTokens(PostAnvilParser::IDENTIFIER);
}

tree::TerminalNode* PostAnvilParser::VarInstanceAttrContext::IDENTIFIER(size_t i) {
  return getToken(PostAnvilParser::IDENTIFIER, i);
}

tree::TerminalNode* PostAnvilParser::VarInstanceAttrContext::DOT() {
  return getToken(PostAnvilParser::DOT, 0);
}

PostAnvilParser::VarInstanceAttrContext::VarInstanceAttrContext(AttributeContext *ctx) { copyFrom(ctx); }

void PostAnvilParser::VarInstanceAttrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVarInstanceAttr(this);
}
void PostAnvilParser::VarInstanceAttrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVarInstanceAttr(this);
}

std::any PostAnvilParser::VarInstanceAttrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitVarInstanceAttr(this);
  else
    return visitor->visitChildren(this);
}
PostAnvilParser::AttributeContext* PostAnvilParser::attribute() {
  AttributeContext *_localctx = _tracker.createInstance<AttributeContext>(_ctx, getState());
  enterRule(_localctx, 108, PostAnvilParser::RuleAttribute);

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    setState(696);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 78, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<PostAnvilParser::InstanceAttrContext>(_localctx);
      enterOuterAlt(_localctx, 1);
      setState(669);
      match(PostAnvilParser::SELF);
      setState(670);
      match(PostAnvilParser::DOT);
      setState(671);
      match(PostAnvilParser::IDENTIFIER);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<PostAnvilParser::ClassAttrContext>(_localctx);
      enterOuterAlt(_localctx, 2);
      setState(672);
      match(PostAnvilParser::STRING);
      setState(673);
      match(PostAnvilParser::DOT);
      setState(674);
      match(PostAnvilParser::IDENTIFIER);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<PostAnvilParser::VarInstanceAttrContext>(_localctx);
      enterOuterAlt(_localctx, 3);
      setState(675);
      match(PostAnvilParser::IDENTIFIER);
      setState(676);
      match(PostAnvilParser::DOT);
      setState(677);
      match(PostAnvilParser::IDENTIFIER);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<PostAnvilParser::DynamicInstanceAttrContext>(_localctx);
      enterOuterAlt(_localctx, 4);
      setState(678);
      match(PostAnvilParser::SELF);
      setState(679);
      match(PostAnvilParser::DOT);
      setState(680);
      match(PostAnvilParser::LPAREN);
      setState(681);
      expr();
      setState(682);
      match(PostAnvilParser::RPAREN);
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<PostAnvilParser::DynamicClassAttrContext>(_localctx);
      enterOuterAlt(_localctx, 5);
      setState(684);
      match(PostAnvilParser::STRING);
      setState(685);
      match(PostAnvilParser::DOT);
      setState(686);
      match(PostAnvilParser::LPAREN);
      setState(687);
      expr();
      setState(688);
      match(PostAnvilParser::RPAREN);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<PostAnvilParser::DynamicVarAttrContext>(_localctx);
      enterOuterAlt(_localctx, 6);
      setState(690);
      match(PostAnvilParser::IDENTIFIER);
      setState(691);
      match(PostAnvilParser::DOT);
      setState(692);
      match(PostAnvilParser::LPAREN);
      setState(693);
      expr();
      setState(694);
      match(PostAnvilParser::RPAREN);
      break;
    }

    default:
      break;
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Comp_opContext ------------------------------------------------------------------

PostAnvilParser::Comp_opContext::Comp_opContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Comp_opContext::GT() {
  return getToken(PostAnvilParser::GT, 0);
}

tree::TerminalNode* PostAnvilParser::Comp_opContext::LT() {
  return getToken(PostAnvilParser::LT, 0);
}

tree::TerminalNode* PostAnvilParser::Comp_opContext::GE() {
  return getToken(PostAnvilParser::GE, 0);
}

tree::TerminalNode* PostAnvilParser::Comp_opContext::LE() {
  return getToken(PostAnvilParser::LE, 0);
}

tree::TerminalNode* PostAnvilParser::Comp_opContext::EQ() {
  return getToken(PostAnvilParser::EQ, 0);
}

tree::TerminalNode* PostAnvilParser::Comp_opContext::NE() {
  return getToken(PostAnvilParser::NE, 0);
}


size_t PostAnvilParser::Comp_opContext::getRuleIndex() const {
  return PostAnvilParser::RuleComp_op;
}

void PostAnvilParser::Comp_opContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComp_op(this);
}

void PostAnvilParser::Comp_opContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComp_op(this);
}


std::any PostAnvilParser::Comp_opContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitComp_op(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Comp_opContext* PostAnvilParser::comp_op() {
  Comp_opContext *_localctx = _tracker.createInstance<Comp_opContext>(_ctx, getState());
  enterRule(_localctx, 110, PostAnvilParser::RuleComp_op);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(698);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & 2269814212194729984) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Add_opContext ------------------------------------------------------------------

PostAnvilParser::Add_opContext::Add_opContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Add_opContext::PLUS() {
  return getToken(PostAnvilParser::PLUS, 0);
}

tree::TerminalNode* PostAnvilParser::Add_opContext::MINUS() {
  return getToken(PostAnvilParser::MINUS, 0);
}


size_t PostAnvilParser::Add_opContext::getRuleIndex() const {
  return PostAnvilParser::RuleAdd_op;
}

void PostAnvilParser::Add_opContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAdd_op(this);
}

void PostAnvilParser::Add_opContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAdd_op(this);
}


std::any PostAnvilParser::Add_opContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitAdd_op(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Add_opContext* PostAnvilParser::add_op() {
  Add_opContext *_localctx = _tracker.createInstance<Add_opContext>(_ctx, getState());
  enterRule(_localctx, 112, PostAnvilParser::RuleAdd_op);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(700);
    _la = _input->LA(1);
    if (!(_la == PostAnvilParser::PLUS

    || _la == PostAnvilParser::MINUS)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Mul_opContext ------------------------------------------------------------------

PostAnvilParser::Mul_opContext::Mul_opContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* PostAnvilParser::Mul_opContext::STAR() {
  return getToken(PostAnvilParser::STAR, 0);
}

tree::TerminalNode* PostAnvilParser::Mul_opContext::SLASH() {
  return getToken(PostAnvilParser::SLASH, 0);
}


size_t PostAnvilParser::Mul_opContext::getRuleIndex() const {
  return PostAnvilParser::RuleMul_op;
}

void PostAnvilParser::Mul_opContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMul_op(this);
}

void PostAnvilParser::Mul_opContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<PostAnvilListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMul_op(this);
}


std::any PostAnvilParser::Mul_opContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<PostAnvilVisitor*>(visitor))
    return parserVisitor->visitMul_op(this);
  else
    return visitor->visitChildren(this);
}

PostAnvilParser::Mul_opContext* PostAnvilParser::mul_op() {
  Mul_opContext *_localctx = _tracker.createInstance<Mul_opContext>(_ctx, getState());
  enterRule(_localctx, 114, PostAnvilParser::RuleMul_op);
  size_t _la = 0;

#if __cplusplus > 201703L
  auto onExit = finally([=, this] {
#else
  auto onExit = finally([=] {
#endif
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(702);
    _la = _input->LA(1);
    if (!(_la == PostAnvilParser::STAR

    || _la == PostAnvilParser::SLASH)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

void PostAnvilParser::initialize() {
#if ANTLR4_USE_THREAD_LOCAL_CACHE
  postanvilParserInitialize();
#else
  ::antlr4::internal::call_once(postanvilParserOnceFlag, postanvilParserInitialize);
#endif
}
