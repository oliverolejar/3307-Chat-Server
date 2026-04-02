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
 * ChatFrame displays incoming messages, shows the list of online users,
 * and allows the user to send messages to the current room. It also processes
 * backend events through a polling timer.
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
    wxStaticText* roomLabel;
    wxStaticText* roomsLabel;
    wxStaticText* usersLabel;
    wxListBox* roomList;
    wxButton* createRoomBtn;
    wxButton* deleteRoomBtn;
    wxTextCtrl* messageView;
    wxListBox* onlineUsersList;
    wxTextCtrl* messageInput;
    wxButton* sendButton;
    wxTimer* pollTimer;
    ClientCore* clientCore;

    std::string currentRoom;
    std::map<std::string, wxString> roomHistory;

    void OnSend(wxCommandEvent& event);

    /**
     * @brief Enables or disables the send button based on input text.
     * @param event The wxWidgets text change event.
     */
    void OnInputChanged(wxCommandEvent& event);
    void OnRoomSelected(wxCommandEvent& event);
    void OnCreateRoom(wxCommandEvent& event);
    void OnDeleteRoom(wxCommandEvent& event);
    void OnTimer(wxTimerEvent& event);

    /**
     * @brief Processes all pending events from the backend event queue.
     */
    void ProcessEvents();

    wxDECLARE_EVENT_TABLE();
};

/// Event identifiers for ChatFrame controls.
enum {
    ID_SEND_BUTTON = wxID_HIGHEST + 1,
    ID_INPUT_BOX,
    ID_POLL_TIMER,
    ID_ROOM_LIST,
    ID_CREATE_ROOM_BTN,
    ID_DELETE_ROOM_BTN
};

#endif
