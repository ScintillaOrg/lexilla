// Scintilla source code edit control
/** @file NestedState.h
 ** Hold per-line nested state in a std::map.
 ** A state continues until it is changed.
 **/
// Copyright 2026 by Neil Hodgson <neilh@scintilla.org>
// The License.txt file describes the conditions under which this software may be distributed.

#ifndef NESTEDSTATE_H
#define NESTEDSTATE_H

namespace Lexilla {

template <typename T>
concept HasEmpty = requires(T t) {
	t.empty();
};

// NestedState holds state for features like interpolations which may be nested.
// Due to the nesting, a vector is commonly used as a stack which will be popped when the
// interpolations complete.
// At the end of each line, the state may be saved if it differs from the previous state.
// No item is stored for lines where the state does not change which decreases memory use
// for many cases. During typing, an added interpolation start will initially be
// unbalanced so would add an entry to every succeeding line if this were not done.
// V must support ==, empty(), and default construction.

template <typename V>
	requires std::equality_comparable<V> && HasEmpty<V> && std::default_initializable<V>
class NestedState {
	std::map<Sci_Position, V> history;
public:
	[[nodiscard]] V StartAt(Sci_Position line) {
		// Truncate history at line as it will be recreated.
		history.erase(history.lower_bound(line), history.end());

		// Return last value in history or empty if none.
		// Since just truncated at line, this must be before line.
		return history.empty() ? V{} : history.rbegin()->second;
	}

	void Save(Sci_Position line, const V &stack) {
		history[line] = stack;
	}

	void SaveIfChanged(Sci_Position line, const V &stack) {
		const bool same = history.empty() ? stack.empty() : (history.rbegin()->second == stack);
		if (!same) {
			history[line] = stack;
		}
	}
};

}

#endif
