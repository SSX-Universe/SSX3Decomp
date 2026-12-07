#include "common.h"

INCLUDE_ASM("dirtysock/cryptmd5", _MD5Transform);

INCLUDE_ASM("dirtysock/cryptmd5", CryptMD5Init);

INCLUDE_ASM("dirtysock/cryptmd5", CryptMD5Update);

INCLUDE_ASM("dirtysock/cryptmd5", CryptMD5Final);

