#pragma once
#include <vcl.h>
#include <vector>
#include <memory>
#include "GLS.SceneViewer.hpp"
#include "GLS.Objects.hpp"
#include "GLS.Scene.hpp"

struct Star {
    int id, type;
    double p[3], v[3], absMag;
    UnicodeString name;
};
class TFormViewerHYG : public TForm {
__published:
    void __fastcall FormCreate(TObject *Sender);
private:
    std::vector<Star> stars;
    TGLSceneViewer *viewer;
    TGLCamera *camera;
    TGLPoints *points[3];
    TTimer *timer;
    TLabel *epoch, *visible;
    TButton *play;
    TComboBox *speed;
    double years;
    DWORD lastTick;
    void readCatalog();
    void renderStars();
    void __fastcall tick(TObject*);
    void __fastcall toggle(TObject*);
    void __fastcall reset(TObject*);
    void __fastcall showData(TObject*);
    void __fastcall home(TObject*);
public:
    std::unique_ptr<TStringList> lines;
    __fastcall TFormViewerHYG(TComponent *Owner);
};
extern PACKAGE TFormViewerHYG *FormViewerHYG;
