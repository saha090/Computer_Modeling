#pragma once
#include <vcl.h>
#include "GLS.SceneViewer.hpp"
#include "GLS.Objects.hpp"
#include "GLS.Scene.hpp"

class TFormMesh : public TForm {
__published:
    void __fastcall FormCreate(TObject *Sender);
private:
    TGLSceneViewer *viewer;
    TGLCamera *camera;
    TGLLines *mesh[2];
    TGLPoints *stars[2];
    TComboBox *scope,*mode;
    TLabel *counts[5];
    void __fastcall reload(TObject*);
    void __fastcall change(TObject*);
    void __fastcall home(TObject*);
    void __fastcall files(TObject*);
public:
    __fastcall TFormMesh(TComponent*);
};
extern PACKAGE TFormMesh *FormMesh;
