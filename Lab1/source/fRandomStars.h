
//---------------------------------------------------------------------------

#ifndef fRandomStarsH
#define fRandomStarsH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GLS.SceneViewer.hpp"
#include "GLS.Cadencer.hpp"
#include "GLS.Scene.hpp"
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include "GLS.Objects.hpp"
#include <Vcl.Menus.hpp>
#include <Vcl.Samples.Spin.hpp>
#include "GLS.BaseClasses.hpp"
#include "GLS.Coordinates.hpp"
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TTimer *Timer1;
	TStatusBar *StatusBar1;
	TPanel *PanelLeft;
	TButton *ButtonClear;
	TRadioGroup *rgBlock;
	TButton *btnDraw;
	TMainMenu *MainMenu1;
	TSpinEdit *seNStars;
	TStaticText *StaticText1;
    TRadioGroup *kind;
    TRadioGroup *view;
    TCheckBox *timed;
    TLabel *ScaleInfo;
	TMenuItem *N1;
	TMenuItem *N2;
	TMenuItem *N3;
	TMenuItem *N4;
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall btnDrawClick(TObject *Sender);
    void __fastcall ButtonClearClick(TObject *Sender);
private:
    void __fastcall GLCadencer1Progress(TObject *Sender, const double deltaTime, const double newTime);
	TGLSceneViewer *GLSceneViewer1;
	TGLScene *GLScene1;
	TGLCadencer *GLCadencer1;
	TGLCamera *GLCamera1;
	TGLLightSource *GLLightSource1;
	TGLDummyCube *dcBlock;
	TGLPoints *Stars;

    TGLPoints *batch[101];
    int counts[101], alive;
    unsigned long born;
    double elapsed;
    void __fastcall changeView(TObject *Sender);
    void __fastcall helpClick(TObject *Sender);
    void __fastcall quitClick(TObject *Sender);
    void updateInfo();
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
