#include "core/UndoHistory.h"
#include <utility>

void UndoHistory::record(Move move, UndoState undo) {
    // adds the move and undo state to the history
    undoStack.push_back(
        HistoryEntry{move, std::move(undo)}
    );

    // clears the redo state
    // you can't redo after you make a move
    redoStack.clear();
}

bool UndoHistory::undo(GameState& state) {
    // doing .back() in a empty vector is undefined
    // safety
    if (undoStack.empty())
        return false;

    HistoryEntry entry = std::move(undoStack.back());
    undoStack.pop_back(); // removes it from history

    redoStack.push_back(entry.move); // add it to redo so you can redo the undo
    state.undoMove(entry.move, entry.undo); // undo the move from history
    return true;
}

bool UndoHistory::redo(GameState& state) {
    // doing .back() in a empty vector is undefined
    // safety
    if (redoStack.empty())
        return false;

    Move redoMove = std::move(redoStack.back());
     // apply the redo, before removing from history so an exception doesn't break it
    UndoState undo = state.applyMove(redoMove);

    redoStack.pop_back(); // remove from stack

    // add it back to the undo history so you can undo the redo
    undoStack.push_back(
        HistoryEntry{redoMove, std::move(undo)}
    );

    return true;
}

void UndoHistory::clear() {
    redoStack.clear();
    undoStack.clear();
}
