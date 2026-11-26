#ifndef DIRTYSOCK_TAGS_H
#define DIRTYSOCK_TAGS_H

// DirtySock tag fields (key=value text). Real unmangled C library functions.

#ifdef __cplusplus
extern "C" {
#endif

// Parses a signed decimal field value; returns defval only when data is null.
int TagFieldGetNumber(const char* data, int defval);

// Parses the flag letters of a tag field value into a bit set; returns defval when the field is missing.
int TagFieldGetFlags(const char* data, int defval);

// Parses a dotted address ("a.b.c.d") into a packed value; returns defval when the field is missing.
int TagFieldGetAddr(const char* data, int defval);

// Appends "key=" to buffer and returns the end; with no key it empties message.
char* _TagFieldSetupAppend(char* message, char* buffer, char* key);

// Writes the finished "key=value" text in data into the record.
int cDirtysock_tag__TagFieldSetupTerm(char* record, int reclen, const char* data);

// Sets a field to the printable characters of a four-character code.
int cDirtysock_tag_TagFieldSetFourCC(char* record, int reclen, char* name, int value);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_TAGS_H */
