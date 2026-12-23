#pragma once
#include <vcl.h>
#include <vector>
#include "GLS.SceneViewer.hpp"
#include "GLS.Objects.hpp"
#include "GLS.Scene.hpp"

class TFormCube : public TForm {
__published:
    void __fastcall FormCreate(TObject *Sender);
private:
    TGLSceneViewer *viewer;
    TGLCamera *camera;
    TCheckBox *classes[7];
    TComboBox *mode,*face;
    TLabel *total,*details;
    std::vector<float> xyz[7][9];
    int cells[7][6];
    void __fastcall render(TObject *Sender, Gls::Rendercontextinfo::TGLRenderContextInfo &rci);
    void __fastcall change(TObject *Sender);
    void __fastcall home(TObject *Sender);
    void __fastcall toggle(TObject *Sender);
    void __fastcall resizeScene(TObject *Sender);
    void __fastcall files(TObject *Sender);
public:
    __fastcall TFormCube(TComponent *owner);
};
extern PACKAGE TFormCube *FormCube;
