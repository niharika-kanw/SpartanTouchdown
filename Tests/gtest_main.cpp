#include <pch.h>
#include "gtest/gtest.h"
#include <wx/filefn.h>
#include <wx/app.h>

/**
 * mock class for the application
 */
class TestApp : public wxApp {
public:
    /**
     * initialization
     * @return if it worked
     */
    bool OnInit() override {
        wxSetWorkingDirectory(L"..");
        wxInitAllImageHandlers();
        return true;
    }
};

wxIMPLEMENT_APP_NO_MAIN(TestApp);

int main(int argc, char** argv) {
    // Initialize wxWidgets
    wxApp::SetInstance(new TestApp());
    wxEntryStart(argc, argv);
    wxTheApp->OnInit();

    testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();

    // Cleanup
    wxTheApp->OnExit();
    wxEntryCleanup();
    
    return result;
}