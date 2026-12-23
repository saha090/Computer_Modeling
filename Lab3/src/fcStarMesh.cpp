#include <vcl.h>
#include <cstdio>
#pragma hdrstop
#include "fcStarMesh.h"
#undef SetForm
#include "GLS.SimpleNavigation.hpp"
#pragma package(smart_init)
#pragma link "GLS.SceneViewer"
#pragma link "GLS.Scene"
#pragma link "GLS.Objects"
#pragma link "GLS.BaseClasses"
#pragma link "GLS.Coordinates"
#pragma link "GLS.SimpleNavigation"
#pragma resource "*.dfm"

TFormMesh *FormMesh;
__fastcall TFormMesh::TFormMesh(TComponent *owner): TForm(owner) {}
static UnicodeString folder(){
    return ExpandFileName(ExtractFilePath(Application->ExeName)+L"..\\..\\data\\");
}
static TLabel *labelAt(TPanel *p,int y,UnicodeString text,int size=16,int color=0xEEDACB){
    TLabel *l=new TLabel(p); l->Parent=p;
    l->Left=p->ScaleValue(20); l->Top=p->ScaleValue(y);
    l->Font->Height=-p->ScaleValue(size);
    l->Font->Color=TColor(color); l->Caption=text; return l;
}
static TComboBox *combo(TPanel *p,int y){
    TComboBox *c=new TComboBox(p); c->Parent=p;
    c->Style=csDropDownList; c->SetBounds(p->ScaleValue(20),p->ScaleValue(y),p->Width-2*p->ScaleValue(20),p->ScaleValue(38)); return c;
}
static void button(TPanel *p,int y,UnicodeString text,TNotifyEvent click){
    TButton *b=new TButton(p); b->Parent=p;
    b->SetBounds(p->ScaleValue(20),p->ScaleValue(y),p->Width-2*p->ScaleValue(20),p->ScaleValue(38)); b->Caption=text; b->OnClick=click;
}
static const int sizes[]={1,5,20,50};
void __fastcall TFormMesh::FormCreate(TObject *Sender){
    Caption=L"StarMesh   /   Окрестность Солнца";
    Constraints->MinHeight=ScaleValue(708); Constraints->MinWidth=ScaleValue(860);
    TPanel *p=new TPanel(this); p->Parent=this;
    p->Align=alLeft; p->Width=ScaleValue(300);
    p->Font->Height=-ScaleValue(16); p->BevelOuter=bvNone;
    p->ParentBackground=false; p->Color=TColor(RGB(18,30,49));
    labelAt(p,16,L"StarMesh",26,clWhite);
    labelAt(p,56,L"HYG    /    108 956 узлов",16);
    labelAt(p,98,L"Область просмотра",16);
    scope=combo(p,127);
    scope->Items->Add(L"Солнце");
    for(int i=1;i<4;i++) scope->Items->Add(IntToStr(sizes[i])+L" ближайших ячеек");
    scope->ItemIndex=0;
    labelAt(p,174,L"Отображение",16);
    mode=combo(p,203);
    mode->Items->Add(L"Обе сетки"); mode->Items->Add(L"Только Делоне");
    mode->Items->Add(L"Только Вороной"); mode->Items->Add(L"Только звёзды");
    mode->ItemIndex=0;
    labelAt(p,251,L"Делоне",21,RGB(94,187,255));
    counts[0]=labelAt(p,285,L""); counts[1]=labelAt(p,312,L"");
    labelAt(p,351,L"Вороной",21,RGB(255,185,76));
    for(int i=2;i<5;i++) counts[i]=labelAt(p,385+27*(i-2),L"");
    button(p,483,L"Исходный ракурс",home);
    button(p,530,L"Открыть папку данных",files);
    labelAt(p,586,L"ЛКМ    Вращение",15);
    labelAt(p,612,L"Колесо    Масштаб",15);
    labelAt(p,638,L"Крупная точка    Солнце",15,clWhite);
    TGLScene *scene=new TGLScene(this);
    TGLDummyCube *center=(TGLDummyCube*)scene->Objects->AddNewChild(__classid(TGLDummyCube));
    for(int i=0;i<2;i++){
        mesh[i]=(TGLLines*)center->AddNewChild(__classid(TGLLines));
        mesh[i]->SplineMode=lsmSegments; mesh[i]->NodesAspect=lnaInvisible;
        mesh[i]->LineColor->AsWinColor=TColor(i?RGB(255,179,49):RGB(49,134,212));
        mesh[i]->LineWidth=i?2.5:1;
    }
    for(int i=0;i<2;i++){
        stars[i]=(TGLPoints*)center->AddNewChild(__classid(TGLPoints));
        stars[i]->Static=false; stars[i]->Size=i?14:7;
    }
    camera=(TGLCamera*)scene->Objects->AddNewChild(__classid(TGLCamera));
    camera->TargetObject=center; camera->DepthOfView=1000;
    viewer=new TGLSceneViewer(this); viewer->Camera=camera;
    viewer->Buffer->BackgroundColor=TColor(RGB(5,12,25));
    viewer->Parent=this; viewer->Align=alClient;
    TGLSimpleNavigation *nav=new TGLSimpleNavigation(this);
    nav->Options=TGLSimpleNavigationOptions(); nav->Form=this; nav->GLSceneViewer=viewer;
    scope->OnChange=reload; mode->OnChange=change;
    reload(this);
}
void __fastcall TFormMesh::reload(TObject*){
    UnicodeString path=folder()+L"view"+IntToStr(sizes[scope->ItemIndex])+L".txt";
    FILE *f=_wfopen(path.c_str(),L"r");
    if(!f) throw Exception(L"Нет файла "+path);
    try {
        int n[5];
        const wchar_t *names[]={L"Звёзды",L"Рёбра",L"Вершины",L"Рёбра",L"Грани"};
        for(int i=0;i<5;i++){
            if(fscanf(f,"%d",&n[i])!=1 || n[i]<1 || n[i]>100000) throw Exception(path);
            counts[i]->Caption=UnicodeString(names[i])+L"     "+IntToStr(n[i]);
        }
        for(int i=0;i<2;i++){
            stars[i]->Positions->Clear(); stars[i]->Colors->Clear();
            mesh[i]->Nodes->Clear();
        }
        for(int i=0;i<n[0];i++){
            int id; float x,y,z; char c;
            if(fscanf(f,"%d%f%f%f %c",&id,&x,&y,&z,&c)!=5) throw Exception(path);
            TGLPoints *s=stars[id==1?1:0];
            s->Positions->Add(x,y,z);
            if(id==1) s->Colors->AddPoint(1,.95f,.48f);
            else if(c=='K'||c=='M') s->Colors->AddPoint(1,.54f,.45f);
            else s->Colors->AddPoint(.86f,.94f,1);
        }
        for(int i=0;i<2;i++) for(int j=0;j<2*n[1+2*i];j++){
            float x,y,z;
            if(fscanf(f,"%f%f%f",&x,&y,&z)!=3) throw Exception(path);
            mesh[i]->AddNode(x,y,z);
        }
    } __finally { fclose(f); }
    home(this); change(this);
}
void __fastcall TFormMesh::change(TObject*){
    int m=mode->ItemIndex;
    mesh[0]->Visible=m==0||m==1; mesh[1]->Visible=m==0||m==2;
    viewer->Invalidate();
}
void __fastcall TFormMesh::home(TObject*){
    const float scale[]={1,1.42f,1.8f,2.1f};
    float k=scale[scope->ItemIndex];
    camera->Up->SetVector(0,1,0); camera->Position->SetPoint(5*k,4*k,8*k);
    camera->FocalLength=102; viewer->Invalidate();
}
void __fastcall TFormMesh::files(TObject*){
    ShellExecuteW(Handle,L"open",folder().c_str(),NULL,NULL,SW_SHOWNORMAL);
}
