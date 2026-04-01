#include <wx/wx.h>
#include "LoginFrame.h"

class MyApp : public wxApp {
public:
    virtual bool OnInit() {
        LoginFrame* login = new LoginFrame();
        login->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);