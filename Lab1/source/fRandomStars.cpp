#include <vcl.h>
#pragma hdrstop
#include "fRandomStars.h"
#undef SetForm
#include "GLS.SimpleNavigation.hpp"
#include "Cloud.h"
#pragma package(smart_init)
#pragma link "GLS.SceneViewer"
#pragma link "GLS.Cadencer"
#pragma link "GLS.Scene"
#pragma link "GLS.Objects"
#pragma link "GLS.BaseClasses"
#pragma link "GLS.Coordinates"
#pragma link "GLS.SimpleNavigation"
#pragma resource "*.dfm"

TForm1* Form1;
static CloudRandom rng(GetTickCount());
static TGLSimpleNavigation *nav;
static const float rainbow[][3]={{1,0,0},{1,.5f,0},{1,1,0},{0,1,0},
    {0,.75f,1},{0,0,1},{.65f,0,1}};

__fastcall TForm1::TForm1(TComponent* Owner): TForm(Owner) {}

void __fastcall TForm1::FormCreate(TObject *Sender) {
    // Create GLScene at runtime so the IDE only loads standard VCL controls.
    GLScene1=new TGLScene(this);
    dcBlock=(TGLDummyCube*)GLScene1->Objects->AddNewChild(__classid(TGLDummyCube));
    dcBlock->CubeSize=1024;
    dcBlock->ShowAxes=true;
    dcBlock->VisibleAtRunTime=true;
    Stars=(TGLPoints*)dcBlock->AddNewChild(__classid(TGLPoints));
    Stars->Static=false;
    GLLightSource1=(TGLLightSource*)GLScene1->Objects->AddNewChild(__classid(TGLLightSource));
    GLCamera1=(TGLCamera*)GLScene1->Objects->AddNewChild(__classid(TGLCamera));
    GLCamera1->DepthOfView=6000;
    GLSceneViewer1=new TGLSceneViewer(this);
    GLSceneViewer1->Camera=GLCamera1;
    GLSceneViewer1->Buffer->BackgroundColor=clBlack;
    GLSceneViewer1->Parent=this;
    GLSceneViewer1->Align=alClient;
    view->OnClick=changeView;
    N4->OnClick=quitClick;
    N3->OnClick=helpClick;
    TMenuItem *clearItem=new TMenuItem(this);
    clearItem->Caption=ButtonClear->Caption;
    clearItem->OnClick=ButtonClearClick;
    N2->Add(clearItem);
    dcBlock->Position->SetPoint(512,512,512);
    GLCamera1->FocalLength=90;
    nav=new TGLSimpleNavigation(this);
    nav->Options=TGLSimpleNavigationOptions();
    nav->Form=this;
    changeView(this);
    Stars->Size=5;
    for(int k=-512;k<=512;k+=128) {
        Stars->Positions->Add(k,0,0); Stars->Colors->AddPoint(1,0,0);
        Stars->Positions->Add(0,k,0); Stars->Colors->AddPoint(0,1,0);
        Stars->Positions->Add(0,0,k); Stars->Colors->AddPoint(0,.5f,1);
    }
    GLCadencer1=new TGLCadencer(this);
    GLCadencer1->Scene=GLScene1;
    GLCadencer1->OnProgress=GLCadencer1Progress;
    updateInfo();
}
void __fastcall TForm1::changeView(TObject *Sender) {
    nav->GLSceneViewer=NULL;
    GLCamera1->Up->SetVector(0,1,0);
    if(view->ItemIndex==0) {
        GLCamera1->Position->SetPoint(1760,1440,2112);
        GLCamera1->TargetObject=dcBlock;
        nav->GLSceneViewer=GLSceneViewer1;
    } else {
        GLCamera1->TargetObject=NULL;
        GLCamera1->Position->SetPoint(512,512,512);
        GLCamera1->Direction->SetVector(0,0,-1);
    }
}
void __fastcall TForm1::helpClick(TObject *Sender) {
    ShowMessage(L"Выберите форму и тип объектов, затем нажмите «Построить».\n"
        L"Внешняя камера: ЛКМ — вращение, колесо — масштаб.\n"
        L"Камера в центре смотрит вдоль −Z. Оси: X красная, Y зелёная, Z синяя.\n"
        L"Для сравнения FPS отключите свечение перед построением.");
}
void __fastcall TForm1::quitClick(TObject *Sender) { Close(); }
void TForm1::updateInfo() {
    StatusBar1->Panels->Items[0]->Text=UnicodeString(L"Объектов: ")+IntToStr(alive)+L"     Построение: "+FloatToStrF(elapsed,ffFixed,12,3)+L" с";
}
void __fastcall TForm1::ButtonClearClick(TObject *Sender) {
    for(int i=0;i<=100;++i) {
        if(batch[i]) batch[i]->Free();
        batch[i]=NULL;
        counts[i]=0;
    }
    alive=0;
    elapsed=0;
    updateInfo();
}
void __fastcall TForm1::btnDrawClick(TObject *Sender) {
    const int n=seNStars->Value;
    const bool balls=kind->ItemIndex==1;
    if(balls && n>10000 && MessageDlg(L"Каждая сфера создаётся отдельно. Большое число сфер может исчерпать память Win32. Продолжить?",
       mtWarning,TMsgDlgButtons()<<mbYes<<mbNo,0)!=mrYes) return;
    ButtonClearClick(this);
    LARGE_INTEGER freq,t0,t1;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&t0);
    dcBlock->BeginUpdate();
    try {
        for(int i=0;i<n;++i) {
            Sample p=rng.point(rgBlock->ItemIndex);
            int life=timed->Checked ? 1+rng.pick(100) : 0;
            // Group by expiry time so no point array needs rebuilding per frame.
            if(!batch[life]) {
                batch[life]=(TGLPoints*)dcBlock->AddNewChild(__classid(TGLPoints));
                batch[life]->Size=2;
                if(!balls) {
                    int reserve=life ? n/100+64 : n;
                    batch[life]->Positions->Capacity=reserve;
                    batch[life]->Colors->Capacity=reserve;
                }
            }
            TGLPoints *group=batch[life];
            float x=p.x-512,y=p.y-512,z=p.z-512;
            if(balls) {
                TGLSphere *s=(TGLSphere*)group->AddNewChild(__classid(TGLSphere));
                s->Position->SetPoint(x,y,z);
                s->Radius=float(rng.unit());
                s->Slices=8; s->Stacks=6;
                const float *c=rainbow[rng.pick(7)];
                s->Material->FrontProperties->Emission->SetColor(c[0],c[1],c[2],1);
                s->Material->FrontProperties->Diffuse->SetColor(0,0,0,1);
            } else {
                group->Positions->Add(x,y,z);
                group->Colors->AddPoint(rng.colour(),rng.colour(),rng.colour());
            }
            ++counts[life]; ++alive;
        }
    } __finally { dcBlock->EndUpdate(); }
    QueryPerformanceCounter(&t1);
    elapsed=double(t1.QuadPart-t0.QuadPart)/freq.QuadPart;
    born=GetTickCount();
    GLSceneViewer1->ResetPerformanceMonitor();
    updateInfo();
}
void __fastcall TForm1::GLCadencer1Progress(TObject *Sender, const double deltaTime, const double newTime) {
    unsigned age=(GetTickCount()-born)/1000;
    for(int i=1;i<=100 && i<=int(age);++i) {
        if(!batch[i]) continue;
        batch[i]->Free(); batch[i]=NULL;
        alive-=counts[i]; counts[i]=0;
        updateInfo();
    }
    GLSceneViewer1->Invalidate();
}
void __fastcall TForm1::Timer1Timer(TObject *Sender) {
    StatusBar1->Panels->Items[1]->Text=UnicodeString(L"FPS: ")+FloatToStrF(GLSceneViewer1->FramesPerSecond(),ffFixed,10,2);
    GLSceneViewer1->ResetPerformanceMonitor();
}
