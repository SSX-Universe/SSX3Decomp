#include "common.h"
#include "input/inputparse.h"
#include "input/inputpad.h"
#include "eamath.h"
#include "filesys.h"
#include "bx/memman.h"
#include <stdio.h>
#include <string.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3EF0[] = "button";
char D_004A3EF8[] = "value";
char D_004A3F00[] = "held";
char D_004A3F08[] = "pressed";
char D_004A3F10[] = "repeat";
char D_004A3F18[] = "padtype";
char D_004A3F20[] = "arg";
char D_004A3F28[] = "config";
char D_004A3F30[] = "max";
char D_004A3F38[] = "min";
char D_004A3F40[] = "pow";
char D_004A3F48[] = "atan2";
char D_004A3F50[] = "atan";
char D_004A3F58[] = "sin";
char D_004A3F60[] = "cos";
char D_004A3F68[] = "exp";
char D_004A3F70[] = "log";
char D_004A3F78[] = "floor";
char D_004A3F80[] = "ceil";
char D_004A3F88[] = "abs";
char D_004A3F90[] = "sqrt";
char D_004A3F98[] = "%f";
char D_004A3FA0[] = "%s%s";
char D_004A3FA8[] = "include";
#endif

INCLUDE_ASM("input/inputparse", __15cInputMapParserPCci);
#ifdef SKIP_ASM
cInputMapParser::cInputMapParser(const char* file, int length)
{
    File = file;
    FileLength = length;
    FilePointer = file;
    NumIdentifiers = 0;
    LineNumber = 1;
    IsLineStart = true;
    FileName[0] = 0;
    ErrorFlag = false;
    NumFreeRegisters = 0;
    for (int reg = 63; reg > 0; reg--) {
        FreeRegisters[NumFreeRegisters++] = reg;
    }
    FreeParseNodes = ParseNodes;
    for (int i = 1; i < 2048; i++) {
        ParseNodes[i - 1].Next = &ParseNodes[i];
    }
    ParseNodes[2047].Next = 0;
    parseFile();
}
#endif

INCLUDE_ASM("input/inputparse", error__15cInputMapParserPCce);
#ifdef SKIP_ASM
// Builds "file(line): message" and flags the parse as failed. The text isn't printed in retail.
void cInputMapParser::error(const char* err, ...)
{
    char message[1024];
    va_list args;

    va_start(args, err);
    int length = sprintf(message, "%s(%d): ", FileName, LineNumber);
    vsprintf(message + length, err, args);
    va_end(args);
    ErrorFlag = true;
}
#endif

INCLUDE_ASM("input/inputparse", skipPastSemicolon__15cInputMapParser);
#ifdef SKIP_ASM
// Error recovery: skips to the end of the current statement.
void cInputMapParser::skipPastSemicolon()
{
    while (CurrentToken != kTokenSemicolon && CurrentToken != kTokenEOF) {
        readToken();
    }
    readToken();
}
#endif

INCLUDE_ASM("input/inputparse", newParseNode__15cInputMapParser);
#ifdef SKIP_ASM
cInputMapParser::tParseNode* cInputMapParser::newParseNode()
{
    tParseNode* node = FreeParseNodes;
    FreeParseNodes = node->Next;
    memset(node, 0, sizeof(tParseNode));
    return node;
}
#endif

INCLUDE_RODATA("input/inputparse", D_0048DD40);

INCLUDE_ASM("input/inputparse", freeParseNode__15cInputMapParserPQ215cInputMapParser10tParseNode);
#ifdef SKIP_ASM
// Returns a node and its children to the free list.
void cInputMapParser::freeParseNode(tParseNode* node)
{
    if (!node) {
        return;
    }

    switch (node->Type) {
    case kNodeNull:
    case kNodeReference:
    case kNodeButton:
    case kNodeConfig:
    case kNodeConstant:
    case kNodePow:    // binary, but their children are not freed
    case kNodeAtan2:
        break;
    case kNodeNeg:
    case kNodeNot:
    case kNodeAtan:
    case kNodeSin:
    case kNodeCos:
    case kNodeExp:
    case kNodeLog:
    case kNodeFloor:
    case kNodeCeil:
    case kNodeAbs:
    case kNodeSqrt:
    case kNodeMinRadian:
        freeParseNode(node->Child[0]);
        break;
    case kNodeOr:
    case kNodeAnd:
    case kNodeGR:
    case kNodeGE:
    case kNodeLS:
    case kNodeLE:
    case kNodeEQ:
    case kNodeNE:
    case kNodeAdd:
    case kNodeSub:
    case kNodeMul:
    case kNodeDiv:
    case kNodeMax:
    case kNodeMin:
        freeParseNode(node->Child[0]);
        freeParseNode(node->Child[1]);
        break;
    case kNodeSelection:
        freeParseNode(node->Child[0]);
        freeParseNode(node->Child[1]);
        freeParseNode(node->Child[2]);
        break;
    }

    node->Next = FreeParseNodes;
    FreeParseNodes = node;
}
#endif

INCLUDE_ASM("input/inputparse", lookupButtonName__15cInputMapParserPCc);
#ifdef SKIP_ASM
// Parses "button<number>"; returns the button number, or -1.
int cInputMapParser::lookupButtonName(const char* name)
{
    if (strncasecmp(name, "button", 6) != 0) {
        return -1;
    }

    const char* p = name + 6;
    if (isDigit(*p)) {
        int button = *p++ - '0';
        while (isDigit(*p)) {
            button = button * 10 + (*p++ - '0');
        }
        if (!isAlpha(*p) && *p != '_' && button < 924) {
            return button;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("input/inputparse", lookupModifierName__15cInputMapParserPCc);
#ifdef SKIP_ASM
// Returns kButtonModifier_Num for an unknown name.
eButtonModifiers cInputMapParser::lookupModifierName(const char* name)
{
    if (!strcasecmp(name, "value")) {
        return kButtonModifier_Value;
    }
    if (!strcasecmp(name, "held")) {
        return kButtonModifier_Held;
    }
    if (!strcasecmp(name, "pressed")) {
        return kButtonModifier_Pressed;
    }
    if (!strcasecmp(name, "released")) {
        return kButtonModifier_Released;
    }
    if (!strcasecmp(name, "repeat")) {
        return kButtonModifier_Repeat;
    }
    return kButtonModifier_Num;
}
#endif

INCLUDE_ASM("input/inputparse", lookupConfigName__15cInputMapParserPCc);
#ifdef SKIP_ASM
// Config registers: "padtype" (0), "arg1".."arg7" (1-8) and "config0".."config22" (9-31).
// Returns -1 for anything else.
int cInputMapParser::lookupConfigName(const char* name)
{
    if (!strcasecmp(name, "padtype")) {
        return 0;
    }

    if (!strncasecmp(name, "arg", 3)) {
        const char* p = name + 3;
        if (isDigit(*p)) {
            int arg = *p++ - '0';
            while (isDigit(*p)) {
                arg = arg * 10 + (*p++ - '0');
            }
            if (!isAlpha(*p) && *p != '_' && arg < 8) {
                return arg + 1;
            }
        }
    }

    if (strncasecmp(name, "config", 6) != 0) {
        return -1;
    }

    const char* p = name + 6;
    if (isDigit(*p)) {
        int config = *p++ - '0';
        while (isDigit(*p)) {
            config = config * 10 + (*p++ - '0');
        }
        if (!isAlpha(*p) && *p != '_' && config < 23) {
            return config + 9;
        }
    }
    return -1;
}

#endif

INCLUDE_ASM("input/inputparse", lookupIdentifierName__15cInputMapParserPCc);
#ifdef SKIP_ASM
cInputMapParser::tIdentifier* cInputMapParser::lookupIdentifierName(const char* name)
{
    for (int i = 0; i < NumIdentifiers; i++) {
        if (!strcasecmp(name, Identifiers[i].Name)) {
            return &Identifiers[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("input/inputparse", configToRegister__15cInputMapParseri);
#ifdef SKIP_ASM
int cInputMapParser::configToRegister(int config)
{
    return config + 0x40;
}
#endif

INCLUDE_ASM("input/inputparse", buttonToRegister__15cInputMapParserii);
#ifdef SKIP_ASM
// Each button has a register per modifier.
int cInputMapParser::buttonToRegister(int button, int modifier)
{
    return button * 6 + modifier + 0x60;
}
#endif

INCLUDE_ASM("input/inputparse", readToken__15cInputMapParser);
#ifdef SKIP_ASM
// Reads the next token into CurrentToken, TokenText and (for constants) TokenValue. Skips white space,
// // comments and the "# line "file"" tags written by cInputPreProcessor.
void cInputMapParser::readToken()
{
    int c;

    do {
        c = getChar(0);
        if (c == '\n') {
            readChar();
            LineNumber++;
            IsLineStart = true;
        } else if (c == '#' && IsLineStart) {
            readChar();
            while (isSpace(getChar(0)) && getChar(0) != -1 && getChar(0) != '\n') {
                readChar();
            }
            if (!isDigit(getChar(0))) {
                error("malformed pre-processor line");
                while (getChar(0) != '\n' && getChar(0) != -1) {
                    readChar();
                }
            } else {
                LineNumber = 0;
                while (isDigit(getChar(0))) {
                    LineNumber = LineNumber * 10 + (getChar(0) - '0');
                    readChar();
                }
                while (isSpace(getChar(0)) && getChar(0) != -1 && getChar(0) != '\n') {
                    readChar();
                }
                if (getChar(0) != '"') {
                    error("malformed pre-processor line");
                    while (getChar(0) != '\n' && getChar(0) != -1) {
                        readChar();
                    }
                    c = ' ';
                } else {
                    readChar();
                    char* name = FileName;
                    while (true) {
                        if (getChar(0) == '\n' || getChar(0) == -1) {
                            error("malformed pre-processor line");
                            readChar();
                            break;
                        }
                        if (getChar(0) == '"') {
                            readChar();
                            break;
                        }
                        if (name - FileName < 127) {
                            *name++ = getChar(0);
                        }
                        readChar();
                    }
                    *name = '\0';

                    while (isSpace(getChar(0)) && getChar(0) != -1 && getChar(0) != '\n') {
                        readChar();
                    }
                    if (getChar(0) != '\n') {
                        error("malformed pre-processor line");
                        while (isSpace(getChar(0)) && getChar(0) != -1 && getChar(0) != '\n') {
                            readChar();
                        }
                    } else {
                        readChar();
                    }
                    c = getChar(0);
                }
            }
        } else if (c == '/' && getChar(1) == '/') {
            readChar();
            readChar();
            while (getChar(0) != '\n' && getChar(0) != -1) {
                readChar();
            }
            IsLineStart = false;
            c = ' ';
        } else if (isSpace(c)) {
            readChar();
        }
    } while (isSpace(c));

    IsLineStart = false;
    char* text = TokenText;
    c = getChar(0);
    *text++ = c;

    if (c == -1) {
        readChar();
        *text = '\0';
        CurrentToken = kTokenEOF;
    } else if (c == '!') {
        readChar();
        c = getChar(0);
        if (c == '=') {
            *text++ = c;
            readChar();
            *text = '\0';
            CurrentToken = kTokenNE;
        } else {
            *text = '\0';
            CurrentToken = kTokenNot;
        }
    } else if (c == '+') {
        readChar();
        c = getChar(0);
        if (c == '+') {
            *text++ = c;
            readChar();
            *text = '\0';
            error("Operator '++' not defined.");
            CurrentToken = kTokenError;
        } else {
            *text = '\0';
            CurrentToken = kTokenPlus;
        }
    } else if (c == '-') {
        readChar();
        c = getChar(0);
        if (c == '+') {  // original bug: probably meant '-', so "-+" is reported as '++'
            *text++ = c;
            readChar();
            *text = '\0';
            error("Operator '++' not defined.");
            CurrentToken = kTokenError;
        } else {
            *text = '\0';
            CurrentToken = kTokenMinus;
        }
    } else if (c == '.') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenPeriod;
    } else if (c == '*') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenMul;
    } else if (c == '/') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenDiv;
    } else if (c == '=') {
        readChar();
        c = getChar(0);
        if (c == '=') {
            *text++ = c;
            readChar();
            *text = '\0';
            CurrentToken = kTokenEQ;
        } else {
            *text = '\0';
            CurrentToken = kTokenAssign;
        }
    } else if (c == '<') {
        readChar();
        c = getChar(0);
        if (c == '=') {
            *text++ = c;
            readChar();
            *text = '\0';
            CurrentToken = kTokenLE;
        } else {
            *text = '\0';
            CurrentToken = kTokenLS;
        }
    } else if (c == '>') {
        readChar();
        c = getChar(0);
        if (c == '=') {
            *text++ = c;
            readChar();
            *text = '\0';
            CurrentToken = kTokenGE;
        } else {
            *text = '\0';
            CurrentToken = kTokenGR;
        }
    } else if (c == '&' && getChar(1) == '&') {
        readChar();
        *text++ = getChar(0);
        readChar();
        *text = '\0';
        CurrentToken = kTokenAnd;
    } else if (c == '|' && getChar(1) == '|') {
        readChar();
        *text++ = getChar(0);
        readChar();
        *text = '\0';
        CurrentToken = kTokenOr;
    } else if (c == '(') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenOpenBracket;
    } else if (c == ')') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenCloseBracket;
    } else if (c == ',') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenComma;
    } else if (c == '?') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenQuestion;
    } else if (c == ';') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenSemicolon;
    } else if (c == ':') {
        readChar();
        *text = '\0';
        CurrentToken = kTokenColon;
    } else if (isAlpha(c)) {
        readChar();
        while (true) {
            c = getChar(0);
            if (!isAlpha(c) && !isDigit(c) && c != '_') {
                break;
            }
            if (text - TokenText >= 63) {
                *text = '\0';
                error("Identifer exceeds 64 characters.");
                CurrentToken = kTokenError;
            }
            *text++ = c;
            readChar();
        }
        *text = '\0';

        if (!strcasecmp(TokenText, "max")) {
            CurrentToken = kTokenMax;
        } else if (!strcasecmp(TokenText, "min")) {
            CurrentToken = kTokenMin;
        } else if (!strcasecmp(TokenText, "pow")) {
            CurrentToken = kTokenPow;
        } else if (!strcasecmp(TokenText, "atan2")) {
            CurrentToken = kTokenAtan2;
        } else if (!strcasecmp(TokenText, "atan")) {
            CurrentToken = kTokenAtan;
        } else if (!strcasecmp(TokenText, "sin")) {
            CurrentToken = kTokenSin;
        } else if (!strcasecmp(TokenText, "cos")) {
            CurrentToken = kTokenCos;
        } else if (!strcasecmp(TokenText, "exp")) {
            CurrentToken = kTokenExp;
        } else if (!strcasecmp(TokenText, "log")) {
            CurrentToken = kTokenLog;
        } else if (!strcasecmp(TokenText, "floor")) {
            CurrentToken = kTokenFloor;
        } else if (!strcasecmp(TokenText, "ceil")) {
            CurrentToken = kTokenCeil;
        } else if (!strcasecmp(TokenText, "abs")) {
            CurrentToken = kTokenAbs;
        } else if (!strcasecmp(TokenText, "sqrt")) {
            CurrentToken = kTokenSqrt;
        } else if (!strcasecmp(TokenText, "minradian")) {
            CurrentToken = kTokenMinRadian;
        } else {
            CurrentToken = kTokenIdent;
        }
    } else if (c == '+' || c == '-' || isDigit(c)) {
        readChar();
        while (true) {
            c = getChar(0);
            if (!isDigit(c)) {
                break;
            }
            if (text - TokenText >= 63) {
                *text = '\0';
                error("Constant exceeds 64 characters.");
                CurrentToken = kTokenError;
            }
            *text++ = c;
            readChar();
        }

        if (c == '.' || c == 'E' || c == 'e') {
            if (c == '.') {
                do {
                    if (text - TokenText >= 63) {
                        *text = '\0';
                        error("Constant exceeds 64 characters.");
                        CurrentToken = kTokenError;
                    }
                    *text++ = c;
                    readChar();
                    c = getChar(0);
                } while (isDigit(c));
            }
            if (c == 'E' || c == 'e') {
                if (text - TokenText >= 63) {
                    *text = '\0';
                    error("Constant exceeds 64 characters.");
                    CurrentToken = kTokenError;
                }
                *text++ = c;
                readChar();
                c = getChar(0);
                if (c == '-' || c == '+') {
                    if (text - TokenText >= 63) {
                        *text = '\0';
                        error("Constant exceeds 64 characters.");
                        CurrentToken = kTokenError;
                    }
                    *text++ = c;
                    readChar();
                    c = getChar(0);
                }
                if (!isDigit(c)) {
                    *text = '\0';
                    error("Malformed floating point constant.");
                    CurrentToken = kTokenError;
                }
                do {
                    if (text - TokenText >= 63) {
                        *text = '\0';
                        error("Constant exceeds 64 characters.");
                        CurrentToken = kTokenError;
                    }
                    *text++ = c;
                    readChar();
                    c = getChar(0);
                } while (isDigit(c));
            }
        }
        if (c == 'f') {
            readChar();
            c = getChar(0);
        }
        *text = '\0';
        sscanf(TokenText, "%f", &TokenValue);
        CurrentToken = kTokenConstant;
    } else {
        error("Unexpected character in input '%c'", c);
        *text = '\0';
        readChar();
        CurrentToken = kTokenError;
    }
}
#endif

INCLUDE_ASM("input/inputparse", parseFile__15cInputMapParser);
#ifdef SKIP_ASM
void cInputMapParser::parseFile()
{
    readToken();
    while (CurrentToken != kTokenEOF) {
        parseStatement();
    }
}
#endif

INCLUDE_ASM("input/inputparse", parseStatement__15cInputMapParser);
#ifdef SKIP_ASM
// statement := identifier "=" expression ";"
// Defines a new named expression. On an error the rest of the statement is skipped.
void cInputMapParser::parseStatement()
{
    if (CurrentToken != kTokenIdent) {
        error("Expected identifier in statement.");
        skipPastSemicolon();
        return;
    }
    if (lookupButtonName(TokenText) >= 0) {
        error("Button name used as identifier '%s'", TokenText);
        skipPastSemicolon();
        return;
    }
    if (lookupConfigName(TokenText) >= 0) {
        error("Config name used as identifier '%s'", TokenText);
        skipPastSemicolon();
        return;
    }
    if (lookupIdentifierName(TokenText)) {
        error("Duplicate identifier name '%s'", TokenText);
        skipPastSemicolon();
        return;
    }

    tIdentifier* identifier = &Identifiers[NumIdentifiers];
    CurrentIdentifier = identifier;
    strcpy(identifier->Name, TokenText);
    readToken();

    if (CurrentToken != kTokenAssign) {
        error("Expected '=' in statement.");
        skipPastSemicolon();
        return;
    }
    readToken();

    if (!(identifier->Expression = parseExpression())) {
        skipPastSemicolon();
        return;
    }
    if (CurrentToken != kTokenSemicolon) {
        error("Expected ';' to end statement.");
        skipPastSemicolon();
        return;
    }
    readToken();
    NumIdentifiers++;
}
#endif

INCLUDE_ASM("input/inputparse", parseExpression__15cInputMapParser);
#ifdef SKIP_ASM
// expression := or-expression [ "?" expression ":" expression ]
// A constant condition selects one branch at parse time.
cInputMapParser::tParseNode* cInputMapParser::parseExpression()
{
    tParseNode* condition = parseOr();
    if (!condition) {
        return 0;
    }
    if (CurrentToken != kTokenQuestion) {
        return condition;
    }

    readToken();
    tParseNode* ifTrue = parseExpression();
    if (!ifTrue) {
        freeParseNode(condition);
        return 0;
    }

    if (CurrentToken != kTokenColon) {
        error("Expected ':' in expression\n");
        freeParseNode(condition);
        freeParseNode(ifTrue);
        return 0;
    }

    readToken();
    tParseNode* ifFalse = parseExpression();
    if (!ifFalse) {
        freeParseNode(condition);
        freeParseNode(ifTrue);
        return 0;
    }

    if (condition->Type == kNodeConstant) {
        if (condition->Value != 0.0f) {
            freeParseNode(ifFalse);
            return ifTrue;
        }
        freeParseNode(ifTrue);
        return ifFalse;
    }

    tParseNode* node = newParseNode();
    node->Type = kNodeSelection;
    node->Child[0] = condition;
    node->Child[1] = ifTrue;
    node->Child[2] = ifFalse;
    return node;
}
#endif

INCLUDE_ASM("input/inputparse", parseOr__15cInputMapParser);
#ifdef SKIP_ASM
// or-expression := and-expression { "||" and-expression }
// Constant operands are folded: a true constant makes the result 1, a false one drops out.
cInputMapParser::tParseNode* cInputMapParser::parseOr()
{
    tParseNode* op0 = parseAnd();
    if (!op0) {
        return 0;
    }

    bool isTrue = false;
    if (op0->Type == kNodeConstant && op0->Value != 0.0f) {
        isTrue = true;
    }

    while (CurrentToken == kTokenOr) {
        readToken();
        tParseNode* right = parseAnd();
        if (!right) {
            freeParseNode(op0);
            return 0;
        }

        if (isTrue) {
            op0->Value = 1.0f;
            freeParseNode(right);
        } else if (right->Type == kNodeConstant) {
            if (right->Value != 0.0f) {
                right->Value = 1.0f;
                freeParseNode(op0);
                op0 = right;
                isTrue = true;
            } else {
                freeParseNode(right);
            }
        } else if (op0->Type == kNodeConstant) {
            freeParseNode(op0);
            op0 = right;
        } else {
            tParseNode* node = newParseNode();
            node->Child[0] = op0;
            node->Child[1] = right;
            node->Type = kNodeOr;
            op0 = node;
        }
    }
    return op0;
}
#endif

INCLUDE_ASM("input/inputparse", parseAnd__15cInputMapParser);
#ifdef SKIP_ASM
// and-expression := compare-expression { "&&" compare-expression }
// Constant operands are folded: a false constant makes the result 0, a true one drops out.
cInputMapParser::tParseNode* cInputMapParser::parseAnd()
{
    tParseNode* op0 = parseCompare();
    if (!op0) {
        return 0;
    }

    bool isFalse = false;
    if (op0->Type == kNodeConstant && op0->Value == 0.0f) {
        isFalse = true;
    }

    while (CurrentToken == kTokenAnd) {
        readToken();
        tParseNode* right = parseCompare();
        if (!right) {
            freeParseNode(op0);
            return 0;
        }

        if (isFalse) {
            freeParseNode(right);
        } else if (right->Type == kNodeConstant) {
            if (right->Value == 0.0f) {
                freeParseNode(op0);
                op0 = right;
                isFalse = true;
            } else {
                freeParseNode(right);
                if (op0->Type == kNodeConstant) {
                    op0->Value = 1.0f;
                }
            }
        } else if (op0->Type == kNodeConstant) {
            freeParseNode(op0);
            op0 = right;
        } else {
            tParseNode* node = newParseNode();
            node->Child[0] = op0;
            node->Child[1] = right;
            node->Type = kNodeAnd;
            op0 = node;
        }
    }
    return op0;
}
#endif

INCLUDE_RODATA("input/inputparse", D_0048DDD8);

INCLUDE_RODATA("input/inputparse", D_0048DDE8);

INCLUDE_RODATA("input/inputparse", D_0048DE08);

INCLUDE_RODATA("input/inputparse", D_0048DE28);

INCLUDE_RODATA("input/inputparse", D_0048DE50);

INCLUDE_RODATA("input/inputparse", D_0048DE60);

INCLUDE_RODATA("input/inputparse", D_0048DE80);

INCLUDE_RODATA("input/inputparse", D_0048DEA8);

INCLUDE_RODATA("input/inputparse", D_0048DED0);

INCLUDE_RODATA("input/inputparse", D_0048DEF8);

INCLUDE_RODATA("input/inputparse", D_0048DF20);

INCLUDE_RODATA("input/inputparse", D_0048DF48);

INCLUDE_RODATA("input/inputparse", D_0048DF68);

INCLUDE_RODATA("input/inputparse", D_0048DF88);

INCLUDE_RODATA("input/inputparse", D_0048DFA8);

INCLUDE_ASM("input/inputparse", parseCompare__15cInputMapParser);
#ifdef SKIP_ASM
// compare-expression := sum-expression { ("<" | "<=" | ">=" | ">" | "==" | "!=") sum-expression }
// Comparing two constants gives the constant 1 or 0.
cInputMapParser::tParseNode* cInputMapParser::parseCompare()
{
    tParseNode* op0 = parseSum();
    if (!op0) {
        return 0;
    }

    for (;;) {
        int op;
        switch (CurrentToken) {
        case kTokenLS:
            op = kNodeLS;
            break;
        case kTokenLE:
            op = kNodeLE;
            break;
        case kTokenGE:
            op = kNodeGE;
            break;
        case kTokenGR:
            op = kNodeGR;
            break;
        case kTokenEQ:
            op = kNodeEQ;
            break;
        case kTokenNE:
            op = kNodeNE;
            break;
        default:
            return op0;
        }

        readToken();
        tParseNode* right = parseSum();
        if (!right) {
            freeParseNode(op0);
            return 0;
        }

        if (op0->Type == kNodeConstant && right->Type == kNodeConstant) {
            switch (op) {
            case kNodeLS:
                op0->Value = (op0->Value < right->Value) ? 1.0f : 0.0f;
                break;
            case kNodeLE:
                op0->Value = (op0->Value <= right->Value) ? 1.0f : 0.0f;
                break;
            case kNodeGE:
                op0->Value = (op0->Value >= right->Value) ? 1.0f : 0.0f;
                break;
            case kNodeGR:
                op0->Value = (op0->Value > right->Value) ? 1.0f : 0.0f;
                break;
            case kNodeEQ:
                op0->Value = (op0->Value == right->Value) ? 1.0f : 0.0f;
                break;
            case kNodeNE:
                op0->Value = (op0->Value != right->Value) ? 1.0f : 0.0f;
                break;
            }
            freeParseNode(right);
        } else {
            tParseNode* node = newParseNode();
            node->Child[0] = op0;
            node->Type = op;
            node->Child[1] = right;
            op0 = node;
        }
    }
}
#endif

INCLUDE_ASM("input/inputparse", parseSum__15cInputMapParser);
#ifdef SKIP_ASM
// sum-expression := product-expression { ("+" | "-") product-expression }
// Constants are collected into one running constant node.
cInputMapParser::tParseNode* cInputMapParser::parseSum()
{
    tParseNode* left = parseProduct();
    if (!left) {
        return 0;
    }

    int op;
    tParseNode* constant = (left->Type == kNodeConstant) ? left : 0;

    for (;;) {
        switch (CurrentToken) {
        case kTokenPlus:
            op = kNodeAdd;
            break;
        case kTokenMinus:
            op = kNodeSub;
            break;
        default:
            return left;
        }

        readToken();
        tParseNode* right = parseProduct();
        if (!right) {
            freeParseNode(left);
            return 0;
        }

        if (right->Type == kNodeConstant) {
            if (constant) {
                switch (op) {
                case kNodeAdd:
                    constant->Value += right->Value;
                    break;
                case kNodeSub:
                    constant->Value -= right->Value;
                    break;
                }
                freeParseNode(right);
            } else {
                // The first constant becomes the running constant; "x - c" is stored as "x + -c".
                constant = right;
                if (op == kNodeSub) {
                    right->Value = -right->Value;
                }
                tParseNode* node = newParseNode();
                node->Child[0] = left;
                node->Type = kNodeAdd;
                node->Child[1] = right;
                left = node;
            }
        } else {
            tParseNode* node = newParseNode();
            node->Child[0] = left;
            node->Type = op;
            node->Child[1] = right;
            left = node;
        }
    }
}
#endif

INCLUDE_ASM("input/inputparse", parseProduct__15cInputMapParser);
#ifdef SKIP_ASM
// product-expression := term { ("*" | "/") term }
// Constants are collected into one running constant node.
cInputMapParser::tParseNode* cInputMapParser::parseProduct()
{
    tParseNode* left = parseTerm();
    if (!left) {
        return 0;
    }

    int op;
    tParseNode* constant = (left->Type == kNodeConstant) ? left : 0;

    for (;;) {
        switch (CurrentToken) {
        case kTokenMul:
            op = kNodeMul;
            break;
        case kTokenDiv:
            op = kNodeDiv;
            break;
        default:
            return left;
        }

        readToken();
        tParseNode* right = parseTerm();
        if (!right) {
            freeParseNode(left);
            return 0;
        }

        if (right->Type == kNodeConstant) {
            if (constant) {
                switch (op) {
                case kNodeMul:
                    constant->Value *= right->Value;
                    break;
                case kNodeDiv:
                    constant->Value /= right->Value;
                    break;
                }
                freeParseNode(right);
            } else {
                // The first constant becomes the running constant; "x / c" is stored as "x * (1 / c)".
                constant = right;
                if (op == kNodeDiv) {
                    right->Value = 1.0f / right->Value;
                }
                tParseNode* node = newParseNode();
                node->Child[0] = left;
                node->Type = kNodeMul;
                node->Child[1] = right;
                left = node;
            }
        } else {
            tParseNode* node = newParseNode();
            node->Child[0] = left;
            node->Type = op;
            node->Child[1] = right;
            left = node;
        }
    }
}
#endif

INCLUDE_RODATA("input/inputparse", D_0048E008);

INCLUDE_RODATA("input/inputparse", D_0048E028);

INCLUDE_RODATA("input/inputparse", D_0048E048);

INCLUDE_RODATA("input/inputparse", D_0048E070);

INCLUDE_RODATA("input/inputparse", D_0048E098);

INCLUDE_RODATA("input/inputparse", D_0048E0B8);

INCLUDE_RODATA("input/inputparse", D_0048E0D8);

INCLUDE_ASM("input/inputparse", parseTerm__15cInputMapParser);
#ifdef SKIP_ASM
// term := button["." modifier] | config | identifier["." modifier] | constant
//       | ("+" | "-" | "!") term | "(" expression ")" | function "(" arguments ")"
cInputMapParser::tParseNode* cInputMapParser::parseTerm()
{
    tParseNode* ex;

    // The unary plus loops back to the token switch (retail's control flow).
again:
    switch (CurrentToken) {
    case kTokenIdent: {
        const char* name = TokenText;

        int button = lookupButtonName(name);
        if (button >= 0) {
            readToken();
            int modifier = kButtonModifier_Default;
            if (CurrentToken == kTokenPeriod) {
                readToken();
                if (CurrentToken != kTokenIdent) {
                    error("Expected modifier after button.");
                    return 0;
                }
                modifier = lookupModifierName(name);
                if (modifier == kButtonModifier_Num) {
                    error("Illegal modifier on button: %s.", name);
                    return 0;
                }
                readToken();
            }
            ex = newParseNode();
            ex->Type = kNodeButton;
            ex->Input.Index = button;
            ex->Input.Modifier = modifier;
            return ex;
        }

        int config = lookupConfigName(name);
        if (config >= 0) {
            readToken();
            ex = newParseNode();
            ex->Type = kNodeConfig;
            ex->Input.Index = config;
            return ex;
        }

        tIdentifier* identifier = lookupIdentifierName(name);
        if (identifier) {
            readToken();
            if (identifier == CurrentIdentifier) {
                error("Recursive identifier definition.");
                return 0;
            }

            int modifier = kButtonModifier_Default;
            if (CurrentToken == kTokenPeriod) {
                readToken();
                if (CurrentToken != kTokenIdent) {
                    error("Expected modifier after button.");
                    return 0;
                }
                modifier = lookupModifierName(name);
                if (modifier == kButtonModifier_Num) {
                    error("Illegal modifier on reference: %s.", name);
                    return 0;
                }
                readToken();
            }

            // A reference to a constant is replaced by a copy of the constant.
            int type = identifier->Expression->Type;
            if (type == kNodeConstant) {
                ex = newParseNode();
                ex->Type = type;
                ex->Value = identifier->Expression->Value;
                return ex;
            }
            ex = newParseNode();
            ex->Type = kNodeReference;
            ex->Ref.Identifier = identifier;
            ex->Ref.Modifier = modifier;
            return ex;
        }
        error("Unexpected identifier: '%s'", name);
        return 0;
    }

    case kTokenConstant: {
        ex = newParseNode();
        ex->Type = kNodeConstant;
        ex->Value = TokenValue;
        readToken();
        return ex;
    }

    case kTokenPlus:
        readToken();
        goto again;

    case kTokenMinus: {
        readToken();
        tParseNode* term = parseTerm();
        if (!term) {
            return 0;
        }
        if (term->Type == kNodeConstant) {
            term->Value = -term->Value;
            return term;
        }
        ex = newParseNode();
        ex->Type = kNodeNeg;
        ex->Child[0] = term;
        return ex;
    }

    case kTokenNot: {
        readToken();
        tParseNode* term = parseTerm();
        if (!term) {
            return 0;
        }
        if (term->Type == kNodeConstant) {
            term->Value = (term->Value == 0.0f) ? 1.0f : 0.0f;
            return term;
        }
        ex = newParseNode();
        ex->Type = kNodeNot;
        ex->Child[0] = term;
        return ex;
    }

    case kTokenOpenBracket: {
        readToken();
        ex = parseExpression();
        if (CurrentToken != kTokenCloseBracket) {
            error("Expected ')' in expression");
            freeParseNode(ex);
            return 0;
        }
        readToken();
        return ex;
    }

    case kTokenMax:
        readToken();
        return parseBinaryFunc(kNodeMax);
    case kTokenMin:
        readToken();
        return parseBinaryFunc(kNodeMin);
    case kTokenPow:
        readToken();
        return parseBinaryFunc(kNodePow);
    case kTokenAtan2:
        readToken();
        return parseBinaryFunc(kNodeAtan2);
    case kTokenAtan:
        readToken();
        return parseUnaryFunc(kNodeAtan);
    case kTokenSin:
        readToken();
        return parseUnaryFunc(kNodeSin);
    case kTokenCos:
        readToken();
        return parseUnaryFunc(kNodeCos);
    case kTokenExp:
        readToken();
        return parseUnaryFunc(kNodeExp);
    case kTokenLog:
        readToken();
        return parseUnaryFunc(kNodeLog);
    case kTokenFloor:
        readToken();
        return parseUnaryFunc(kNodeFloor);
    case kTokenCeil:
        readToken();
        return parseUnaryFunc(kNodeCeil);
    case kTokenAbs:
        readToken();
        return parseUnaryFunc(kNodeAbs);
    case kTokenSqrt:
        readToken();
        return parseUnaryFunc(kNodeSqrt);
    case kTokenMinRadian:
        readToken();
        return parseUnaryFunc(kNodeMinRadian);

    default:
        error("Expected term in expression");
        return 0;
    }
}
#endif

INCLUDE_ASM("input/inputparse", parseBinaryFunc__15cInputMapParserQ215cInputMapParser9eNodeType);
#ifdef SKIP_ASM
// binary-function := name "(" expression "," expression ")"   (the name has already been read)
// Constant arguments are evaluated at parse time; min and max use the g++ <? and >? operators.
cInputMapParser::tParseNode* cInputMapParser::parseBinaryFunc(eNodeType type)
{
    if (CurrentToken != kTokenOpenBracket) {
        error("Expected '(' in expression");
        return 0;
    }
    readToken();

    tParseNode* a = parseExpression();
    if (!a) {
        return 0;
    }
    if (CurrentToken != kTokenComma) {
        error("Expected ',' in expression");
        freeParseNode(a);
        return 0;
    }
    readToken();

    tParseNode* b = parseExpression();
    if (!b) {
        return 0;
    }
    if (CurrentToken != kTokenCloseBracket) {
        error("Expected ')' in expression");
        freeParseNode(a);
        freeParseNode(b);
        return 0;
    }
    readToken();

    if (a->Type == kNodeConstant && b->Type == kNodeConstant) {
        switch (type) {
        case kNodeMin:
            a->Value = b->Value <? a->Value;
            break;
        case kNodeMax:
            a->Value = b->Value >? a->Value;
            break;
        case kNodePow:
            a->Value = EA::Math::fPow(a->Value, b->Value);
            break;
        case kNodeAtan2:
            a->Value = EA::Math::fATan2(a->Value, b->Value);
            break;
        }
        freeParseNode(b);
        return a;
    }

    tParseNode* node = newParseNode();
    node->Type = type;
    node->Child[0] = a;
    node->Child[1] = b;
    return node;
}
#endif

INCLUDE_RODATA("input/inputparse", D_0048E198);

INCLUDE_RODATA("input/inputparse", D_0048E1B8);

INCLUDE_ASM("input/inputparse", parseUnaryFunc__15cInputMapParserQ215cInputMapParser9eNodeType);
#ifdef SKIP_ASM
// unary-function := name "(" expression ")"   (the name has already been read)
// A constant argument is evaluated at parse time.
cInputMapParser::tParseNode* cInputMapParser::parseUnaryFunc(eNodeType type)
{
    if (CurrentToken != kTokenOpenBracket) {
        error("Expected '(' in expression");
        return 0;
    }
    readToken();

    tParseNode* arg = parseExpression();
    if (!arg) {
        return 0;
    }
    if (CurrentToken != kTokenCloseBracket) {
        error("Expected ')' in expression");
        freeParseNode(arg);
        return 0;
    }
    readToken();

    if (arg->Type == kNodeConstant) {
        switch (type) {
        case kNodeAtan:
            arg->Value = EA::Math::fATan(arg->Value);
            break;
        case kNodeSin:
            arg->Value = EA::Math::fSin(arg->Value);
            break;
        case kNodeCos:
            arg->Value = EA::Math::fCos(arg->Value);
            break;
        case kNodeExp:
            arg->Value = EA::Math::fExp(arg->Value);
            break;
        case kNodeLog:
            arg->Value = EA::Math::fLog(arg->Value);
            break;
        case kNodeFloor:
            arg->Value = EA::Math::fFloor(arg->Value);
            break;
        case kNodeCeil:
            arg->Value = EA::Math::fCeil(arg->Value);
            break;
        case kNodeAbs:
            arg->Value = EA::Math::fAbs(arg->Value);
            break;
        case kNodeSqrt:
            arg->Value = EA::Math::fSqrt(arg->Value);
            break;
        case kNodeMinRadian:
            arg->Value = minradian(arg->Value);
            break;
        }
        return arg;
    }

    tParseNode* node = newParseNode();
    node->Type = type;
    node->Child[0] = arg;
    return node;
}
#endif

INCLUDE_ASM("input/inputparse", compileStatement__15cInputMapParserPCcP12tInputOpCodei16eButtonModifiers);
#ifdef SKIP_ASM
// Compiles the named expression into op codes, ending with kInputOpCodeEnd.
// Returns the number of op codes written, or -1 on an error.
int cInputMapParser::compileStatement(const char* id, tInputOpCode* codes, int clen, eButtonModifiers defaultModifier)
{
    tIdentifier* identifier = lookupIdentifierName(id);
    if (!identifier) {
        error("unknown identifier '%s'\n", id);
        return -1;
    }

    int reg = 0;
    int count = compileParseNode(identifier->Expression, reg, codes, clen, defaultModifier);
    clen -= count;
    codes += count;

    if (clen <= 0) {
        error("opcode buffer overflow");
        return -1;
    }

    codes->Base.opcode = kInputOpCodeEnd;
    codes->Base.pad = 0;
    return count + 1;
}
#endif

INCLUDE_RODATA("input/inputparse", D_0048E208);

INCLUDE_RODATA("input/inputparse", D_0048E228);

INCLUDE_RODATA("input/inputparse", D_0048E240);

INCLUDE_RODATA("input/inputparse", D_0048E268);

INCLUDE_ASM("input/inputparse", compileParseNode__15cInputMapParserPQ215cInputMapParser10tParseNodeRiP12tInputOpCodei16eButtonModifiers);
#ifdef SKIP_ASM
// Compiles one expression node into op codes. The value ends up in reg: if reg is -1 on entry, a button or
// config node just sets reg to its own register and writes nothing. Returns the number of op codes, or -1.
int cInputMapParser::compileParseNode(tParseNode* node, int& reg, tInputOpCode* codes, int clen,
                                      eButtonModifiers defaultModifier)
{
    switch (node->Type) {
    case kNodeConstant:
        getOutputRegister(reg);
        if (reg < 0) {
            error("failed to allocate temporary register");
            return -1;
        }
        if (clen < 2) {
            error("opcode buffer overflow");
            return -1;
        }
        codes[0].Load.opcode = kInputOpCodeLoad;
        codes[0].Load.dest = reg;
        codes[0].Load.pad = 0;
        codes[1].Float.value = node->Value;
        return 2;

    case kNodeReference:
        if (node->Ref.Modifier != kButtonModifier_Default) {
            defaultModifier = (eButtonModifiers)node->Ref.Modifier;
        }
        return compileParseNode(node->Ref.Identifier->Expression, reg, codes, clen, defaultModifier);

    case kNodeButton: {
        int input = buttonToRegister(node->Input.Index,
                                     node->Input.Modifier == kButtonModifier_Default ? defaultModifier : node->Input.Modifier);
        if (reg == -1) {
            reg = input;
            return 0;
        }
        if (clen <= 0) {
            error("opcode buffer overflow");
            return -1;
        }
        codes->Unary.opcode = kInputOpCodeMove;
        codes->Unary.dest = reg;
        codes->Unary.operand = input;
        codes->Unary.pad = 0;
        return 1;
    }

    case kNodeConfig:
        if (reg == -1) {
            reg = configToRegister(node->Input.Index);
            return 0;
        }
        if (clen <= 0) {
            error("opcode buffer overflow");
            return -1;
        }
        codes->Unary.opcode = kInputOpCodeMove;
        codes->Unary.dest = reg;
        codes->Unary.operand = configToRegister(node->Input.Index);
        codes->Unary.pad = 0;
        return 1;

    case kNodeSelection: {
        // condition ? a : b  ->  cond; BranchFalse cond, +A; a; Branch +B; b
        int condition = -1;
        int countCond = compileParseNode(node->Child[0], condition, codes, clen, defaultModifier);
        if (countCond < 0) {
            return -1;
        }
        codes += countCond;
        clen -= countCond;
        if (clen <= 0) {
            error("opcode buffer overflow");
            return -1;
        }
        codes->Branch.opcode = kInputOpCodeBranchFalse;
        codes->Branch.operand = condition;
        freeOutputRegister(condition);
        clen--;

        int countTrue = compileParseNode(node->Child[1], reg, codes + 1, clen, defaultModifier);
        if (countTrue < 0) {
            return -1;
        }
        if (countTrue + 1 > 0xFFFF) {
            error("branch offset overflow");
            return -1;
        }
        codes->Branch.offset = countTrue + 1;
        codes += countTrue + 1;
        clen -= countTrue;
        if (clen <= 0) {
            error("opcode buffer overflow");
            return -1;
        }
        codes->Branch.opcode = kInputOpCodeBranch;
        codes->Branch.operand = 0;

        int countFalse = compileParseNode(node->Child[2], reg, codes + 1, clen - 1, defaultModifier);
        if (countFalse < 0) {
            return -1;
        }
        if (countFalse > 0xFFFF) {
            error("branch offset overflow");
            return -1;
        }
        codes->Branch.offset = countFalse;
        return countCond + countTrue + countFalse + 2;
    }

    case kNodeOr:    return compileBinaryNode(node, reg, codes, clen, kInputOpCodeOr, defaultModifier);
    case kNodeAnd:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodeAnd, defaultModifier);
    case kNodeGR:    return compileBinaryNode(node, reg, codes, clen, kInputOpCodeGR, defaultModifier);
    case kNodeGE:    return compileBinaryNode(node, reg, codes, clen, kInputOpCodeGE, defaultModifier);
    case kNodeLS:    return compileBinaryNode(node, reg, codes, clen, kInputOpCodeLS, defaultModifier);
    case kNodeLE:    return compileBinaryNode(node, reg, codes, clen, kInputOpCodeLE, defaultModifier);
    case kNodeEQ:    return compileBinaryNode(node, reg, codes, clen, kInputOpCodeEQ, defaultModifier);
    case kNodeNE:    return compileBinaryNode(node, reg, codes, clen, kInputOpCodeNE, defaultModifier);
    case kNodeAdd:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodeAdd, defaultModifier);
    case kNodeSub:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodeSub, defaultModifier);
    case kNodeMul:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodeMul, defaultModifier);
    case kNodeDiv:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodeDiv, defaultModifier);
    case kNodeMax:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodeMax, defaultModifier);
    case kNodeMin:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodeMin, defaultModifier);
    case kNodePow:   return compileBinaryNode(node, reg, codes, clen, kInputOpCodePow, defaultModifier);
    case kNodeAtan2: return compileBinaryNode(node, reg, codes, clen, kInputOpCodeAtan2, defaultModifier);

    case kNodeAtan:      return compileUnaryNode(node, reg, codes, clen, kInputOpCodeAtan, defaultModifier);
    case kNodeSin:       return compileUnaryNode(node, reg, codes, clen, kInputOpCodeSin, defaultModifier);
    case kNodeCos:       return compileUnaryNode(node, reg, codes, clen, kInputOpCodeCos, defaultModifier);
    case kNodeExp:       return compileUnaryNode(node, reg, codes, clen, kInputOpCodeExp, defaultModifier);
    case kNodeLog:       return compileUnaryNode(node, reg, codes, clen, kInputOpCodeLog, defaultModifier);
    case kNodeFloor:     return compileUnaryNode(node, reg, codes, clen, kInputOpCodeFloor, defaultModifier);
    case kNodeCeil:      return compileUnaryNode(node, reg, codes, clen, kInputOpCodeCeil, defaultModifier);
    case kNodeAbs:       return compileUnaryNode(node, reg, codes, clen, kInputOpCodeAbs, defaultModifier);
    case kNodeSqrt:      return compileUnaryNode(node, reg, codes, clen, kInputOpCodeSqrt, defaultModifier);
    case kNodeMinRadian: return compileUnaryNode(node, reg, codes, clen, kInputOpCodeMinRadian, defaultModifier);
    case kNodeNeg:       return compileUnaryNode(node, reg, codes, clen, kInputOpCodeNeg, defaultModifier);
    case kNodeNot:       return compileUnaryNode(node, reg, codes, clen, kInputOpCodeNot, defaultModifier);
    }
    return -1;
}
#endif

INCLUDE_ASM("input/inputparse", compileBinaryNode__15cInputMapParserPQ215cInputMapParser10tParseNodeRiP12tInputOpCodei13eInputOpCodes16eButtonModifiers);
#ifdef SKIP_ASM
// Compiles node's two operands, then one op code: reg = op(operand1, operand2).
// Returns the number of op codes, or -1.
int cInputMapParser::compileBinaryNode(tParseNode* node, int& reg, tInputOpCode* codes, int clen, eInputOpCodes opcode,
                                       eButtonModifiers defaultModifier)
{
    int operand1 = -1;
    int count1 = compileParseNode(node->Child[0], operand1, codes, clen, defaultModifier);
    if (count1 < 0) {
        return -1;
    }
    codes += count1;
    clen -= count1;

    int operand2 = -1;
    int count2 = compileParseNode(node->Child[1], operand2, codes, clen, defaultModifier);
    if (count2 < 0) {
        return -1;
    }
    codes += count2;
    clen -= count2;

    freeOutputRegister(operand2);
    freeOutputRegister(operand1);
    getOutputRegister(reg);
    if (reg < 0) {
        error("failed to allocate temporary register");
        return -1;
    }
    if (clen <= 0) {
        error("opcode buffer overflow");
        return -1;
    }

    codes->Binary.opcode = opcode;
    codes->Binary.dest = reg;
    codes->Binary.operand1 = operand1;
    codes->Binary.operand2 = operand2;
    return count1 + count2 + 1;
}
#endif

INCLUDE_ASM("input/inputparse", compileUnaryNode__15cInputMapParserPQ215cInputMapParser10tParseNodeRiP12tInputOpCodei13eInputOpCodes16eButtonModifiers);
#ifdef SKIP_ASM
// Compiles node's operand, then one op code: reg = op(operand). Returns the number of op codes, or -1.
int cInputMapParser::compileUnaryNode(tParseNode* node, int& reg, tInputOpCode* codes, int clen, eInputOpCodes opcode,
                                      eButtonModifiers defaultModifier)
{
    int operand = -1;
    int count = compileParseNode(node->Child[0], operand, codes, clen, defaultModifier);
    if (count < 0) {
        return -1;
    }
    codes += count;
    clen -= count;

    freeOutputRegister(operand);
    getOutputRegister(reg);
    if (reg < 0) {
        error("failed to allocate temporary register");
        return -1;
    }
    if (clen <= 0) {
        error("opcode buffer overflow");
        return -1;
    }

    codes->Unary.opcode = opcode;
    codes->Unary.dest = reg;
    codes->Unary.operand = operand;
    codes->Unary.pad = 0;
    return count + 1;
}
#endif

INCLUDE_ASM("input/inputparse", __10cInputExec);
#ifdef SKIP_ASM
cInputExec::cInputExec()
{
    DefaultButtonModifier = kButtonModifier_Value;
}
#endif

INCLUDE_ASM("input/inputparse", getRegister__10cInputExeci);
#ifdef SKIP_ASM
float cInputExec::getRegister(int reg)
{
    if (reg >= 0 && reg < 64) {
        return Temp[reg];
    }
    if (reg >= 64 && reg < 96) {
        return getConfig(reg - 64);
    }

    int button = reg - 96;
    if (button >= 0 && button < 924) {
        return getButton(button / 6, (eButtonModifiers)(button % 6));
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("input/inputparse", getTempReg__10cInputExeci);
#ifdef SKIP_ASM
float& cInputExec::getTempReg(int reg)
{
    return Temp[reg];
}
#endif

INCLUDE_ASM("input/inputparse", getButton__10cInputExeci16eButtonModifiers);
#ifdef SKIP_ASM
float cInputExec::getButton(int button, eButtonModifiers modifier)
{
    switch (modifier) {
    case kButtonModifier_Value:
        return Pad->getButtonValue(button);
    case kButtonModifier_Held:
        return Pad->isButtonHeld(button);
    case kButtonModifier_Pressed:
        return Pad->isButtonPressed(button);
    case kButtonModifier_Released:
        return Pad->isButtonReleased(button);
    case kButtonModifier_Repeat:
        return Pad->isButtonRepeated(button);
    case kButtonModifier_Default:
        return getButton(button, DefaultButtonModifier);
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("input/inputparse", getConfig__10cInputExeci);
#ifdef SKIP_ASM
// Config register 0 is always 0.
float cInputExec::getConfig(int reg)
{
    if (reg == 0) {
        return 0.0f;
    }
    return Config[reg];
}
#endif

INCLUDE_ASM("input/inputparse", execute__10cInputExecP9cInputPadP12tInputOpCode);
#ifdef SKIP_ASM
// Runs compiled op codes against pad until kInputOpCodeEnd. The result is left in temporary register 0.
float cInputExec::execute(cInputPad* pad, tInputOpCode* program)
{
    int pc = 0;
    bool done = false;
    Pad = pad;

    while (!done) {
        tInputOpCode* op = &program[pc++];
        switch (op->Base.opcode) {
        case kInputOpCodeLoad:
            getTempReg(op->Load.dest) = program[pc++].Float.value;
            break;
        case kInputOpCodeMove:
            getTempReg(op->Unary.dest) = getRegister(op->Unary.operand);
            break;
        case kInputOpCodeBranchFalse:
            if (getRegister(op->Branch.operand) != 0.0f) {
                break;
            }
            // fall through
        case kInputOpCodeBranch:
            pc += op->Branch.offset;
            break;
        case kInputOpCodeOr:
            getTempReg(op->Binary.dest) =
                getRegister(op->Binary.operand1) != 0.0f || getRegister(op->Binary.operand2) != 0.0f;
            break;
        case kInputOpCodeAnd:
            getTempReg(op->Binary.dest) =
                getRegister(op->Binary.operand1) != 0.0f && getRegister(op->Binary.operand2) != 0.0f;
            break;
        case kInputOpCodeGR:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) > getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeGE:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) >= getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeLS:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) < getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeLE:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) <= getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeEQ:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) == getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeNE:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) != getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeAdd:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) + getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeSub:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) - getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeMul:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) * getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeDiv:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) / getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeMax:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) > getRegister(op->Binary.operand2)
                                              ? getRegister(op->Binary.operand1)
                                              : getRegister(op->Binary.operand2);
            break;
        case kInputOpCodeMin:
            getTempReg(op->Binary.dest) = getRegister(op->Binary.operand1) < getRegister(op->Binary.operand2)
                                              ? getRegister(op->Binary.operand1)
                                              : getRegister(op->Binary.operand2);
            break;
        case kInputOpCodePow:
            getTempReg(op->Binary.dest) =
                EA::Math::fPow(getRegister(op->Binary.operand1), getRegister(op->Binary.operand2));
            break;
        case kInputOpCodeAtan2:
            getTempReg(op->Binary.dest) =
                EA::Math::fATan2(getRegister(op->Binary.operand1), getRegister(op->Binary.operand2));
            break;
        case kInputOpCodeAtan:
            getTempReg(op->Unary.dest) = EA::Math::fATan(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeSin:
            getTempReg(op->Unary.dest) = EA::Math::fSin(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeCos:
            getTempReg(op->Unary.dest) = EA::Math::fCos(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeExp:
            getTempReg(op->Unary.dest) = EA::Math::fExp(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeLog:
            getTempReg(op->Unary.dest) = EA::Math::fLog(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeFloor:
            getTempReg(op->Unary.dest) = EA::Math::fFloor(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeCeil:
            getTempReg(op->Unary.dest) = EA::Math::fCeil(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeAbs:
            getTempReg(op->Unary.dest) = EA::Math::fAbs(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeSqrt:
            getTempReg(op->Unary.dest) = EA::Math::fSqrt(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeMinRadian:
            getTempReg(op->Unary.dest) = minradian(getRegister(op->Unary.operand));
            break;
        case kInputOpCodeNeg:
            getTempReg(op->Unary.dest) = -getRegister(op->Unary.operand);
            break;
        case kInputOpCodeNot:
            getTempReg(op->Unary.dest) = getRegister(op->Unary.operand) == 0.0f;
            break;
        case kInputOpCodeEnd:
            done = true;
            break;
        }
    }
    return getRegister(0);
}
#endif

// The preprocessor's own character classes (the PSP build has them as isspace(int) and isalpha(int) in this
// file). A newline isn't white space here: it ends a line.
static inline bool isspace(int c)
{
    bool space = false;
    if (c == ' ' || c == '\t' || c == '\r') {
        space = true;
    }
    return space;
}

static inline bool isalpha(int c)
{
    bool alpha = false;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
        alpha = true;
    }
    return alpha;
}

INCLUDE_ASM("input/inputparse", loadFileSize__18cInputPreProcessorPCcPi);
#ifdef SKIP_ASM
// Preprocesses fileName (and everything it includes) into one buffer. Returns a copy of the output and
// stores its length in *size.
char* cInputPreProcessor::loadFileSize(const char* fn, int* size)
{
    char path[128];
    char name[32];

    OutputTop = 0;
    OutputLen = 0x800;
    OutputBuf = new ("PreProcBuf", 0, 0) char[0x800];

    const char* slash = strrchr(fn, '/');
    if (slash) {
        slash++;
        int pathLength = slash - fn;
        strncpy(path, fn, pathLength);
        path[pathLength] = '\0';
        strcpy(name, slash);
    } else {
        path[0] = '\0';
        strcpy(name, fn);
    }
    readFile(path, name);

    char* data = new (fn, 0x100, 0) char[OutputTop];
    memcpy(data, OutputBuf, OutputTop);
    delete[] OutputBuf;
    *size = OutputTop;
    return data;
}
#endif

INCLUDE_ASM("input/inputparse", readFile__18cInputPreProcessorPCcT1);
#ifdef SKIP_ASM
void cInputPreProcessor::readFile(const char* path, const char* fn)
{
    char fileName[160];
    tInputSource source;

    sprintf(fileName, "%s%s", path, fn);
    source.Data = FILE_loadsize(fileName, &source.DataLen, 0);
    source.ReadPtr = source.Data;
    source.LineNumber = 1;
    readChar(source);
    writeTagLine(source.LineNumber, fileName);
    while (copyLine(source, path, fn)) {
    }
    delete[] source.Data;
}
#endif

INCLUDE_ASM("input/inputparse", copyLine__18cInputPreProcessorRQ218cInputPreProcessor12tInputSourcePCcT2);
#ifdef SKIP_ASM
// Copies one line to the output, handling a # command or a comment at its start.
// Returns false at the end of the source.
bool cInputPreProcessor::copyLine(tInputSource& isrc, const char* path, const char* fn)
{
    while (isspace(CurrentChar)) {
        writeChar(CurrentChar);
        readChar(isrc);
        if (CurrentChar < 0) {
            return false;
        }
    }

    int c = CurrentChar;
    if (c == '#') {
        readChar(isrc);
        readCmdLine(isrc, path, fn);
        return CurrentChar >= 0;
    }

    if (c == '/') {
        readChar(isrc);
        if (CurrentChar == '/') {
            skipCppComment(isrc, path, fn);
            return CurrentChar >= 0;
        }
        if (CurrentChar == '*') {
            readChar(isrc);
            skipCComment(isrc, path, fn);
            return CurrentChar >= 0;
        }
        writeChar('/');
    }

    while (CurrentChar >= 0) {
        writeChar(CurrentChar);
        if (CurrentChar == '\n') {
            isrc.LineNumber++;
            readChar(isrc);
            break;
        }
        readChar(isrc);
    }
    return CurrentChar >= 0;
}
#endif

INCLUDE_ASM("input/inputparse", writeString__18cInputPreProcessorPCc);
#ifdef SKIP_ASM
void cInputPreProcessor::writeString(const char* d)
{
    while (*d) {
        writeChar(*d++);
    }
}
#endif

INCLUDE_ASM("input/inputparse", writeChar__18cInputPreProcessorc);
#ifdef SKIP_ASM
void cInputPreProcessor::writeChar(char c)
{
    if (OutputTop == OutputLen) {
        // Grow by half, or by at least 1KB.
        int newLength = OutputTop + 0x400;
        if (newLength < OutputTop * 3 / 2) {
            newLength = OutputTop * 3 / 2;
        }
        char* newBuf = new ("PreProcBuf", 0, 0) char[newLength];
        memcpy(newBuf, OutputBuf, OutputLen);
        delete[] OutputBuf;
        OutputBuf = newBuf;
        OutputLen = newLength;
    }
    OutputBuf[OutputTop++] = c;
}
#endif

INCLUDE_ASM("input/inputparse", writeTagLine__18cInputPreProcessoriPCc);
#ifdef SKIP_ASM
// Writes a line marker so errors can be reported against the original file and line.
void cInputPreProcessor::writeTagLine(int line, const char* name)
{
    char text[176];

    sprintf(text, "# %d \"%s\"\n", line, name);
    writeString(text);
}
#endif

INCLUDE_ASM("input/inputparse", readChar__18cInputPreProcessorRQ218cInputPreProcessor12tInputSource);
#ifdef SKIP_ASM
void cInputPreProcessor::readChar(tInputSource& isrc)
{
    if (isrc.ReadPtr == isrc.Data + isrc.DataLen) {
        CurrentChar = -1;
    } else {
        CurrentChar = (unsigned char)*isrc.ReadPtr++;
    }
}
#endif

INCLUDE_ASM("input/inputparse", skipCComment__18cInputPreProcessorRQ218cInputPreProcessor12tInputSourcePCcT2);
#ifdef SKIP_ASM
// Skips a /* */ comment (the opening /* has been read). Newlines are kept so line numbers stay right;
// a comment within one line becomes a space.
void cInputPreProcessor::skipCComment(tInputSource& isrc, const char* path, const char* fn)
{
    bool isBlank = true;

    for (;;) {
        if (CurrentChar == '\n') {
            isrc.LineNumber++;
            isBlank = false;
            writeChar(CurrentChar);
            readChar(isrc);
        } else if (CurrentChar == '*') {
            readChar(isrc);
            if (CurrentChar == '/') {
                readChar(isrc);
                if (isBlank) {
                    writeChar(' ');
                }
                return;
            }
        } else if (CurrentChar < 0) {
            error(isrc, path, fn, "unexpected EOF in comment");
            return;
        } else {
            readChar(isrc);
        }
    }
}
#endif

INCLUDE_ASM("input/inputparse", skipCppComment__18cInputPreProcessorRQ218cInputPreProcessor12tInputSourcePCcT2);
#ifdef SKIP_ASM
// Skips a // comment up to and including the end of the line (the newline is kept).
void cInputPreProcessor::skipCppComment(tInputSource& isrc, const char* path, const char* fn)
{
    while (true) {
        if (CurrentChar == '\n') {
            isrc.LineNumber++;
            writeChar(CurrentChar);
            readChar(isrc);
            return;
        }
        if (CurrentChar >= 0) {
            readChar(isrc);
        } else {
            break;
        }
    }
    error(isrc, path, fn, "unexpected EOF in comment");
}
#endif

INCLUDE_ASM("input/inputparse", skipToEOL__18cInputPreProcessorRQ218cInputPreProcessor12tInputSource);
#ifdef SKIP_ASM
void cInputPreProcessor::skipToEOL(tInputSource& isrc)
{
    do {
        if (CurrentChar < 0) {
            return;
        }
        readChar(isrc);
    } while (CurrentChar != '\n');

    // Step past the newline.
    readChar(isrc);
    isrc.LineNumber++;
}
#endif

INCLUDE_ASM("input/inputparse", readCmdLine__18cInputPreProcessorRQ218cInputPreProcessor12tInputSourcePCcT2);
#ifdef SKIP_ASM
// Handles a # line (the # has been read). The only command is: #include "file", which is read in place
// relative to path, followed by a line tag to return to this file.
void cInputPreProcessor::readCmdLine(tInputSource& isrc, const char* path, const char* fn)
{
    char command[16];
    char fileName[160];
    char returnName[160];

    while (isspace(CurrentChar)) {
        readChar(isrc);
    }
    if (CurrentChar <= 0) {
        error(isrc, path, fn, "unexpected EOF in pre-processor command");
        return;
    }

    char* p = command;
    while (isalpha(CurrentChar)) {
        *p++ = CurrentChar;
        readChar(isrc);
        if (p - command >= 15) {
            break;
        }
    }
    *p = '\0';

    if (strcmp(command, "include") == 0) {
        while (isspace(CurrentChar)) {
            readChar(isrc);
        }
        if (CurrentChar != '"') {
            error(isrc, path, fn, "illegal 'include' directive");
            skipToEOL(isrc);
            return;
        }
        readChar(isrc);

        int length = 0;
        while (CurrentChar != '"') {
            if (CurrentChar < 0 || CurrentChar == '\n') {
                error(isrc, path, fn, "illegal 'include' directive");
                skipToEOL(isrc);
                return;
            }
            fileName[length++] = CurrentChar;
            readChar(isrc);
        }
        fileName[length] = '\0';
        readChar(isrc);

        while (isspace(CurrentChar)) {
            readChar(isrc);
        }
        if (CurrentChar >= 0 && CurrentChar != '\n') {
            error(isrc, path, fn, "illegal 'include' directive");
            skipToEOL(isrc);
            return;
        }
        if (CurrentChar == '\n') {
            isrc.LineNumber++;
        }

        readFile(path, fileName);
        sprintf(returnName, "%s%s", path, fn);
        writeTagLine(isrc.LineNumber, returnName);
        readChar(isrc);
    } else {
        error(isrc, path, fn, "illegal pre-processor directive");
        skipToEOL(isrc);
    }
}
#endif

INCLUDE_ASM("input/inputparse", error__18cInputPreProcessorRQ218cInputPreProcessor12tInputSourcePCcN22);
#ifdef SKIP_ASM
// Reports a preprocessor error; empty in the release build.
void cInputPreProcessor::error(tInputSource& isrc, const char* path, const char* fn, const char* err)
{
}
#endif

INCLUDE_RODATA("input/inputparse", D_0048E3B8);

INCLUDE_RODATA("input/inputparse", D_0048E3C8);

INCLUDE_RODATA("input/inputparse", D_0048E3D8);

INCLUDE_RODATA("input/inputparse", D_0048E3F8);

INCLUDE_RODATA("input/inputparse", D_0048E420);

INCLUDE_RODATA("input/inputparse", D_0048E440);

