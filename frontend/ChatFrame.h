/**
 * @file ChatFrame.h
 * @brief Declares the ChatFrame class used for messaging and user interaction.
 * 
 * ChatFrame provides the main chat interface after a successful login.
 * It displays messages, online users, and allows the user to send messages.
 * It polls the backend for new events using a timer and interacts with ClientCore
 * to send and receive chat data.
 * 
 * @author Jinil Desai
 * @author Gordon Su
 */

#ifndef CHAT_FRAME_H
#define CHAT_FRAME_H

#include <wx/wx.h>
#include <wx/listbox.h>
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
    wxStaticText* roomLabel;    ///< Displays the current room name.
    wxStaticText* usersLabel;   ///< Label for the online users list.
    wxTextCtrl* messageView;    ///< Read-only text area showing chat messages.
    wxListBox* onlineUsersList; ///< List of online users.
    wxTextCtrl* messageInput;   ///< Text field for typing outgoing messages.
    wxButton* sendButton;       ///< Button used to send a message.
    wxTimer* pollTimer;         ///< Timer used to poll backend events.
    ClientCore* clientCore;     ///< Backend connection handler.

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
     * @brief Called periodically by the polling timer to process backend events.
     * @param event The wxWidgets timer event.
     */
    void OnTimer(wxTimerEvent& event);

    /**
     * @brief Processes all pending events from the backend event queue.
     */
    void ProcessEvents();

    wxDECLARE_EVENT_TABLE();
};

/// Event identifiers for ChatFrame controls.
enum {
    ID_SEND_BUTTON = wxID_HIGHEST + 1,  ///< ID for the send button.
    ID_INPUT_BOX,                       ///< ID for the message input box.
    ID_POLL_TIMER                       ///< ID for the polling timer.
};

#endif
