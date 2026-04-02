/**
 * @file ChatFrame.h
 * @brief Declares the ChatFrame class used for messaging and user interaction.
 * 
 * ChatFrame provides the main chat interface after a successful login.
 * It displays messages, online users, and allows the user to send messages.
 * It polls the backend for new events using a timer and interacts with ClientCore
 * to send and receive chat data.
 * 
 * @authors Jinil Desai, Gordon Su
 */

#ifndef CHAT_FRAME_H
#define CHAT_FRAME_H

#include <wx/wx.h>
#include <wx/listbox.h>
#include <map>
#include <unordered_set>
#include <vector>
#include <string>
#include "../backend/src/ChatMessage.h"
#include "../backend/src/ClientCore.h"

/**
 * @class ChatFrame
 * @brief A wxFrame that provides the main chat interface for the messaging client.
 * 
 * ChatFrame displays incoming messages, manages multiple chat rooms,
 * shows online users, and allows the user to send messages
 * to the active room. It also supports creating and deleting rooms,
 * switching between rooms, and maintaining per-room message history.
 * Backend events are processed through a polling timer.
 */

class ChatFrame : public wxFrame {
public:
    /**
     * @brief Constructs the chat window.
     * 
     * Initializes UI components, sets up event handlers, and starts
     * the polling timer used to retrieve events from the backend.
     * 
     * @param title The window title.
     * @param core Pointer to the ClientCore instance managing the connection.
     */
    ChatFrame(const wxString& title, ClientCore* core = nullptr);

    /**
     * @brief Appends a formatted chat message to the message view.
     * @param message The ChatMessage object to display.
     */
    void AppendMessage(const ChatMessage& message);

    /**
     * @brief Updates the displayed room name.
     * @param roomName The name of the active chat room.
     */
    void SetRoom(const wxString& roomName);

    /**
     * @brief Updates the list of online users.
     * @param users A vector of usernames currently online.
     */
    void UpdateOnlineUsers(const std::vector<std::string>& users);

private:
    wxStaticText* roomLabel;    ///< Displays the current room name.
    wxStaticText* roomsLabel;   ///< Label for the room list section.
    wxStaticText* usersLabel;   ///< Label for the online users list.
    wxListBox* roomList;        ///< List of available rooms.
    wxButton* createRoomBtn;    ///< Button used to create a new room.
    wxButton* deleteRoomBtn;    ///< Button used to delete the selected room.
    wxTextCtrl* messageView;    ///< Read-only text area showing messages.
    wxListBox* onlineUsersList; ///< List of online users.
    wxTextCtrl* messageInput;   ///< Text field for typing outgoing messages.
    wxButton* sendButton;       ///< Button used to send a message.
    wxTimer* pollTimer;         ///< Timer used to poll backend events.
    ClientCore* clientCore;     ///< Backend connection handler.

    std::string currentRoom;    ///< Name of the currently active room.
    std::map<std::string, wxString> roomHistory;    ///< Stores message history for each room.

    /**
     * @brief Handles the send button click or Enter key event.
     * @param event The wxWidgets event object.
     */
    void OnSend(wxCommandEvent& event);

    /**
     * @brief Enables or disables the send button based on input text.
     * @param event The wxWidgets text change event.
     */
    void OnInputChanged(wxCommandEvent& event);

    /**
     * @brief Handles selection changes in the room list.
     * 
     * Switches the active room, updates the displayed message history,
     * and notifies the backend of the room change.
     * 
     * @param event The wxWidgets listbox selection event.
     */
    void OnRoomSelected(wxCommandEvent& event);

    /**
     * @brief Handles creation of a new chat room.
     * 
     * Prompts the user for a room name and sends a create-room request
     * to the backend if the name is valid.
     * 
     * @param event The wxWidgets button click event.
     */
    void OnCreateRoom(wxCommandEvent& event);

    /**
     * @brief Handles deletion of the selected chat room.
     * 
     * Prevents deletion of protected rooms, confirms the action with the user,
     * and sends a delete-room request to the backend.
     * 
     * @param event The wxWidgets button click event.
     */
    void OnDeleteRoom(wxCommandEvent& event);

    /**
     * @brief Called periodically by the polling timer to process backend events.
     * @param event The wxWidgets timer event.
     */
    void OnTimer(wxTimerEvent& event);

    /**
     * @brief Processes all pending events from the backend event queue.
     * 
     * Handles message events, online user updates, system notifications,
     * room list updates, and room switching events. Updates the UI
     * and room history accordingly.
     */
    void ProcessEvents();

    wxDECLARE_EVENT_TABLE();
};

/// Event identifiers for ChatFrame controls.
enum {
    ID_SEND_BUTTON = wxID_HIGHEST + 1,  ///< ID for the send button.
    ID_INPUT_BOX,                       ///< ID for the message input box.
    ID_POLL_TIMER,                      ///< ID for the polling timer.
    ID_ROOM_LIST,
    ID_CREATE_ROOM_BTN,
    ID_DELETE_ROOM_BTN
};

#endif
