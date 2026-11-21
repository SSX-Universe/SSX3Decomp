#include "common.h"
#include "input/inputparse.h"
#include <stdio.h>
#include <string.h>

INCLUDE_ASM("input/inputparse", error__15cInputMapParserPCce);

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
    FreeParseNodes = node->Child[0];
    memset(node, 0, sizeof(tParseNode));
    return node;
}
#endif

INCLUDE_ASM("input/inputparse", freeParseNode__15cInputMapParserPQ215cInputMapParser10tParseNode);

INCLUDE_ASM("input/inputparse", lookupButtonName__15cInputMapParserPCc);

INCLUDE_ASM("input/inputparse", cInputMapParser_lookupModifierName);

INCLUDE_ASM("input/inputparse", cInputMapParser_lookupConfigName);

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

INCLUDE_ASM("input/inputparse", cInputMapParser_parseExpression);

INCLUDE_ASM("input/inputparse", parseOr__15cInputMapParser);

INCLUDE_ASM("input/inputparse", parseAnd__15cInputMapParser);

INCLUDE_ASM("input/inputparse", parseCompare__15cInputMapParser);

INCLUDE_ASM("input/inputparse", parseSum__15cInputMapParser);

INCLUDE_ASM("input/inputparse", parseProduct__15cInputMapParser);

INCLUDE_ASM("input/inputparse", cInputMapParser_parseTerm);

INCLUDE_ASM("input/inputparse", cInputMapParser_parseBinaryFunc);

INCLUDE_ASM("input/inputparse", cInputMapParser_parseUnaryFunc);

INCLUDE_ASM("input/inputparse", cInputMapParser_compileStatement);

INCLUDE_ASM("input/inputparse", compileParseNode__15cInputMapParserPQ215cInputMapParser10tParseNodeRiP12tInputOpCodei16eButtonModifiers);

INCLUDE_ASM("input/inputparse", func_00324EC8);

INCLUDE_ASM("input/inputparse", func_003250D8);

INCLUDE_ASM("input/inputparse", func_00325250);

INCLUDE_ASM("input/inputparse", func_00325260);

INCLUDE_ASM("input/inputparse", func_003252E8);

INCLUDE_ASM("input/inputparse", func_003252F8);

INCLUDE_ASM("input/inputparse", func_00325430);

INCLUDE_ASM("input/inputparse", func_00325450);

INCLUDE_ASM("input/inputparse", loadFileSize__18cInputPreProcessorPCcPi);

INCLUDE_ASM("input/inputparse", readFile__18cInputPreProcessorPCcT1);

INCLUDE_ASM("input/inputparse", copyLine__18cInputPreProcessorRQ218cInputPreProcessor12tInputSourcePCcT2);

INCLUDE_ASM("input/inputparse", writeString__18cInputPreProcessorPCc);
#ifdef SKIP_ASM
void cInputPreProcessor::writeString(const char* string)
{
    while (*string) {
        writeChar(*string++);
    }
}
#endif

INCLUDE_ASM("input/inputparse", writeChar__18cInputPreProcessorc);

INCLUDE_ASM("input/inputparse", writeTagLine__18cInputPreProcessoriPCc);
#ifdef SKIP_ASM
// Writes a line marker so errors can be reported against the original file and line.
void cInputPreProcessor::writeTagLine(int line, const char* file)
{
    char text[176];

    sprintf(text, "# %d \"%s\"\n", line, file);
    writeString(text);
}
#endif

INCLUDE_ASM("input/inputparse", readChar__18cInputPreProcessorRQ218cInputPreProcessor12tInputSource);
#ifdef SKIP_ASM
void cInputPreProcessor::readChar(tInputSource& source)
{
    if (source.ReadPtr == source.Data + source.DataLen) {
        CurrentChar = -1;
    } else {
        CurrentChar = (unsigned char)*source.ReadPtr++;
    }
}
#endif

INCLUDE_ASM("input/inputparse", func_003264B0);

INCLUDE_ASM("input/inputparse", func_003265C0);

INCLUDE_ASM("input/inputparse", skipToEOL__18cInputPreProcessorRQ218cInputPreProcessor12tInputSource);
#ifdef SKIP_ASM
void cInputPreProcessor::skipToEOL(tInputSource& source)
{
    do {
        if (CurrentChar < 0) {
            return;
        }
        readChar(source);
    } while (CurrentChar != '\n');

    // Step past the newline.
    readChar(source);
    source.LineNumber++;
}
#endif

