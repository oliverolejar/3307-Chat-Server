#include <wx/wx.h>
#include "ChatFrame.h"

class MyApp : public wxApp {
public:
    virtual bool OnInit() {
        ChatFrame* frame = new ChatFrame("Messaging App");
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);