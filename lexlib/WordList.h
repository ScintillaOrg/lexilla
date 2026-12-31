// Scintilla source code edit control
/** @file WordList.h
 ** Hold a list of words.
 **/
// Copyright 1998-2010 by Neil Hodgson <neilh@scintilla.org>
// The License.txt file describes the conditions under which this software may be distributed.

#ifndef WORDLIST_H
#define WORDLIST_H

namespace Lexilla {

inline constexpr size_t charValues = 0x100;

/**
 */
class WordList {
	// Each word contains at least one character - an empty word acts as sentinel at the end.
	char **words {};
	char *list {};
	size_t len = 0;
	bool onlyLineEnds = false;	///< Delimited by any white space or only line ends
	int starts[charValues];
public:
	explicit WordList(bool onlyLineEnds_ = false) noexcept;
	// Deleted so WordList objects can not be copied.
	WordList(const WordList &) = delete;
	WordList(WordList &&) = delete;
	WordList &operator=(const WordList &) = delete;
	WordList &operator=(WordList &&) = delete;
	~WordList();
	explicit operator bool() const noexcept;
	bool operator!=(const WordList &other) const noexcept;
	[[nodiscard]] int Length() const noexcept;
	void Clear() noexcept;
	bool Set(const char *s, bool lowerCase=false);
	bool InList(const char *s) const noexcept;
	[[nodiscard]] bool InList(std::string_view sv) const noexcept;
	bool InListAbbreviated(const char *s, char marker) const noexcept;
	bool InListAbridged(const char *s, char marker) const noexcept;
	[[nodiscard]] const char *WordAt(int n) const noexcept;
};

}

#endif
