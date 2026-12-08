#include "StudentGroup.h"
#include <vector>

class HistoryManager
{
private:
    std::vector<StudentGroup> undoStack;
    std::vector<StudentGroup> redoStack;
    static const int MAX_HISTORY_SIZE = 50;

public:
    HistoryManager() {}

    // Save current state to undo stack
    void SaveState(StudentGroup* currentGroup)
    {
        if (currentGroup == nullptr) return;

        try
        {
            // Create a copy of the current state
            StudentGroup copy = *currentGroup;  // Use copy assignment
            undoStack.push_back(copy);

            // Clear redo stack when new change is made
            redoStack.clear();

            // Limit history size
            if (undoStack.size() > MAX_HISTORY_SIZE)
            {
                undoStack.erase(undoStack.begin());
            }
        }
        catch (...)
        {
            // Error saving state
        }
    }

    // Undo to previous state
    StudentGroup* Undo(StudentGroup* currentGroup)
    {
        if (undoStack.empty()) return nullptr;

        try
        {
            // Save current state to redo stack
            if (currentGroup != nullptr)
            {
                StudentGroup copy = *currentGroup;
                redoStack.push_back(copy);
            }

            // Get previous state
            StudentGroup previousState = undoStack.back();
            undoStack.pop_back();

            // Create a new copy to return
            StudentGroup* restoredGroup = new StudentGroup(previousState);
            return restoredGroup;
        }
        catch (...)
        {
            return nullptr;
        }
    }

    // Redo to next state
    StudentGroup* Redo(StudentGroup* currentGroup)
    {
        if (redoStack.empty()) return nullptr;

        try
        {
            // Save current state to undo stack
            if (currentGroup != nullptr)
            {
                StudentGroup copy = *currentGroup;
                undoStack.push_back(copy);
            }

            // Get next state
            StudentGroup nextState = redoStack.back();
            redoStack.pop_back();

            // Create a new copy to return
            StudentGroup* restoredGroup = new StudentGroup(nextState);
            return restoredGroup;
        }
        catch (...)
        {
            return nullptr;
        }
    }

    bool CanUndo() const
    {
        return !undoStack.empty();
    }

    bool CanRedo() const
    {
        return !redoStack.empty();
    }

    void Clear()
    {
        undoStack.clear();
        redoStack.clear();
    }
};
