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
int TagFieldGetAddress(const char* data, int defval);

// Parses a date and time field value into seconds since 1970; returns defval when the field is missing.
int TagFieldGetEpoch(const char* data, int defval);

// Parses a date and time field value into its parts; the last argument is 0 at the one call seen.
int TagFieldGetDate(const char* data, int* year, int* month, int* day, int* hour, int* minute, int* second,
                    int offset);

// Copies a field value into buffer (at most buflen bytes), or defval when the field is missing.
int TagFieldGetString(const char* data, char* buffer, int buflen, const char* defval);

// Reads a field value into the binary structure that pattern describes ("l*" is a run of ints).
int TagFieldGetStructure(const char* data, void* buf, int length, const char* pattern);

// Sets a field to the binary structure that pattern describes.
int TagFieldSetStructure(char* record, int reclen, const char* name, const void* data, int length, const char* pattern);

// Returns the value text of the named field, or null.
const char* TagFieldFind(const char* record, const char* name);

// TagFieldFind with the field name given in two parts, either of which may be null.
const char* TagFieldFind2(const char* record, const char* prefix, const char* name);

// Skips the white space at the start of the "~~" field value; returns null when nothing is left.
const char* TagFieldSkip(const char* record);

// Sets the field separator and returns the previous one.
char TagFieldDivider(char divider);

// Appends "key=" to buffer and returns the end; with no key it empties message.
char* _TagFieldNametag(char* message, char* buffer, char* key);

// Writes the finished "key=value" text in data into the record.
int _TagFieldInsert(char* record, int reclen, const char* data);

// Sets a field to a text value.
int TagFieldSetString(char* record, int reclen, const char* name, const char* value);

// Sets a field to a number.
int TagFieldSetNumber(char* record, int reclen, const char* name, int value);

// Sets a field to a date and time ("y.m.d h:mm:ss"); a time of 0 means now.
int TagFieldSetEpoch(char* record, int reclen, const char* name, unsigned int epoch);

// Sets a field to "$" and the bytes of value in hex.
int TagFieldSetBinary(char* record, int reclen, char* name, const void* value, int length);

// Sets a field to the letters of the bits set in value.
int TagFieldSetFlags(char* record, int reclen, char* name, int value);

// Copies the whole "name=value" line of a field from source into record. Returns 0 when source has none.
int TagFieldSetCopy(char* record, int reclen, const char* name, const char* source);

// Packs a field value into a four-character token.
int TagFieldGetToken(const char* data, int defval);

// Sets a field to the printable characters of a four-character token.
int TagFieldSetToken(char* record, int reclen, char* name, int value);

// Replaces the record's first text block with value (appended as "=\n" text).
int TagFieldSetBulk(char* record, int reclen, const char* value);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_TAGS_H */
