#pragma once
#include "Types.h"
#include "UndoState.h"
#include "GameState.h"
#include <vector>

struct HistoryEntry {
    Move move;
    UndoState undo;
};

class UndoHistory {
    std::vector<HistoryEntry> undoStack;
    std::vector<Move> redoStack;
public:
    void record(Move move, UndoState undo);
    bool undo(GameState& state);
    bool redo(GameState& state);
    void clear();
};