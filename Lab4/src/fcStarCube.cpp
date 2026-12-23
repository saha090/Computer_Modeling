#include <vcl.h>
#include <cstdio>
#include <gl/gl.h>
#pragma hdrstop
#include "fcStarCube.h"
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

TFormCube *FormCube;
__fastcall TFormCube::TFormCube(TComponent *owner): TForm(owner) {}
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
static const wchar_t *keys=L"OBAFGKM";
static const int colors[]={RGB(115,152,255),RGB(140,200,255),RGB(236,246,255),
    RGB(255,244,198),RGB(255,215,95),RGB(255,155,73),RGB(255,98,89)};

void __fastcall TFormCube::FormCreate(TObject *Sender){
    Caption=L"StarCube   /   Окрестность Солнца";
    Constraints->MinHeight=ScaleValue(702); Constraints->MinWidth=ScaleValue(820);
    TPanel *p=new TPanel(this); p->Parent=this;
    p->Align=alLeft; p->Width=ScaleValue(292);
    p->Font->Height=-ScaleValue(16); p->BevelOuter=bvNone;
    p->ParentBackground=false; p->Color=TColor(RGB(18,30,49));
    labelAt(p,16,L"StarCube",26,clWhite);
    labelAt(p,56,L"HYG    /    Куб 1000 св. лет");
    labelAt(p,100,L"Спектральные классы",18,clWhite);
    for(int i=0;i<7;i++){
        UnicodeString name=UnicodeString(keys[i]);
        UnicodeString path=folder()+name+L".bin";
        FILE *f=_wfopen(path.c_str(),L"rb");
        if(!f) throw Exception(L"Выполните Compute.cmd. Отсутствует "+path);
        try {
            if(fread(cells[i],4,6,f)!=6) throw Exception(path);
            for(int j=0;j<9;j++){
                int n;
                if(fread(&n,4,1,f)!=1 || n<0 || n>2000000) throw Exception(path);
                xyz[i][j].resize(3*n);
                if(n && fread(&xyz[i][j][0],12,n,f)!=(unsigned)n) throw Exception(path);
            }
        } __finally { fclose(f); }
        TCheckBox *c=new TCheckBox(p); classes[i]=c; c->Parent=p;
        int x=20+130*(i%2), y=138+32*(i/2);
        c->SetBounds(ScaleValue(x),ScaleValue(y),ScaleValue(18),ScaleValue(26));
        c->Caption=L"";
        TLabel *key=labelAt(p,y+2,name+L"    "+IntToStr(int(xyz[i][0].size()/3)),16,colors[i]);
        key->Left=ScaleValue(x+23); key->Tag=i; key->OnClick=toggle;
        key->Cursor=crHandPoint;
        c->Checked=i==2; c->OnClick=change;
    }
    labelAt(p,280,L"Модель");
    mode=combo(p,306);
    mode->Items->Add(L"Звёзды"); mode->Items->Add(L"Делоне");
    mode->Items->Add(L"Вороной"); mode->Items->Add(L"Сечения Вороного");
    mode->ItemIndex=0;
    labelAt(p,352,L"Грань куба");
    face=combo(p,378);
    face->Items->Add(L"Все шесть граней");
    const wchar_t *sides[]={L"−X",L"+X",L"−Y",L"+Y",L"−Z",L"+Z"};
    for(int j=0;j<6;j++) face->Items->Add(sides[j]);
    face->ItemIndex=0;
    total=labelAt(p,432,L"",18,clWhite);
    details=labelAt(p,463,L"");
    button(p,510,L"Исходный ракурс",home);
    button(p,558,L"Таблицы SQLite",files);
    labelAt(p,620,L"ЛКМ   Вращение     Колесо   Зум",15);
    TGLScene *scene=new TGLScene(this);
    TGLDummyCube *center=(TGLDummyCube*)scene->Objects->AddNewChild(__classid(TGLDummyCube));
    center->CubeSize=1000;
    TGLDirectOpenGL *drawing=(TGLDirectOpenGL*)center->AddNewChild(__classid(TGLDirectOpenGL));
    drawing->UseBuildList=false; drawing->OnRender=render;
    camera=(TGLCamera*)scene->Objects->AddNewChild(__classid(TGLCamera));
    camera->TargetObject=center; camera->DepthOfView=30000;
    viewer=new TGLSceneViewer(this); viewer->Camera=camera;
    viewer->Buffer->BackgroundColor=TColor(RGB(5,12,25));
    viewer->Parent=this; viewer->Align=alClient;
    TGLSimpleNavigation *nav=new TGLSimpleNavigation(this);
    nav->Options=TGLSimpleNavigationOptions(); nav->Form=this; nav->GLSceneViewer=viewer;
    mode->OnChange=change; face->OnChange=change;
    this->OnResize=resizeScene;
    change(mode);
}

void __fastcall TFormCube::change(TObject *Sender){
    int m=mode->ItemIndex, f=face->ItemIndex, n=0, edges=0, polygons=0;
    face->Enabled=m==3;
    for(int i=0;i<7;i++) if(classes[i]->Checked){
        n+=xyz[i][0].size()/3;
        edges+=xyz[i][m].size()/6;
        for(int j=0;j<6;j++) if(!f || f==j+1) polygons+=cells[i][j];
    }
    total->Caption=L"Звёзд     "+IntToStr(n);
    if(!n) details->Caption=L"Выберите класс";
    else if(m==0) details->Caption=L"Радиус отбора    500 св. лет";
    else if(m==3) details->Caption=L"Многоугольников    "+IntToStr(polygons);
    else details->Caption=L"Рёбер в кубе    "+IntToStr(edges);
    if(Sender==face || Sender==mode) home(Sender);
    viewer->Invalidate();
}

void __fastcall TFormCube::home(TObject *Sender){
    int j=face->ItemIndex-1;
    camera->Up->SetVector(0,1,0);
    if(mode->ItemIndex==3 && j>=0){
        float v[]={0,0,0}; v[j/2]=(j%2?1:-1)*2200;
        if(j/2==1) camera->Up->SetVector(0,0,1);
        camera->Position->SetPoint(v[0],v[1],v[2]);
    } else camera->Position->SetPoint(1450,1100,2300);
    resizeScene(this);
}

void __fastcall TFormCube::toggle(TObject *Sender){
    TCheckBox *c=classes[((TLabel*)Sender)->Tag];
    c->Checked=!c->Checked;
}

void __fastcall TFormCube::resizeScene(TObject *Sender){
    int w=viewer->Width, h=viewer->Height;
    if(w>0 && h>0) camera->FocalLength=0.205f*(w<h?w:h);
    viewer->Invalidate();
}

void __fastcall TFormCube::render(TObject *Sender, Gls::Rendercontextinfo::TGLRenderContextInfo &rci){
    int m=mode->ItemIndex,f=m==3?face->ItemIndex:0;
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
    glEnableClientState(GL_VERTEX_ARRAY);
    glDisableClientState(GL_COLOR_ARRAY);
    glLineWidth(1.5f); glColor3ub(86,123,164);
    glBegin(GL_LINES);
    for(int k=0;k<3;k++) for(int a=-500;a<=500;a+=1000) for(int b=-500;b<=500;b+=1000){
        float v[3]; v[(k+1)%3]=a; v[(k+2)%3]=b;
        if(f && (k==(f-1)/2 || v[(f-1)/2]!=(f%2?-500:500))) continue;
        v[k]=-500; glVertex3fv(v); v[k]=500; glVertex3fv(v);
    }
    glEnd();
    for(int i=0;i<7;i++) if(classes[i]->Checked){
        int c=colors[i];
        glColor3ub(GetRValue(c),GetGValue(c),GetBValue(c));
        glLineWidth(m==3 || i==0?2.5f:1.f);
        glPointSize(i==0?10.f:4.f);
        for(int j=0;j<9;j++){
            if(j==0 && m==3) continue;
            if((j==1 || j==2) && j!=m) continue;
            if(j>=3 && (m<2 || (f && j!=f+2))) continue;
            std::vector<float> &v=xyz[i][j];
            if(v.empty()) continue;
            glVertexPointer(3,GL_FLOAT,0,&v[0]);
            glDrawArrays(j?GL_LINES:GL_POINTS,0,v.size()/3);
        }
    }
    glPopClientAttrib(); glPopAttrib();
}

void __fastcall TFormCube::files(TObject *Sender){
    UnicodeString path=ExpandFileName(folder()+L"..\\tables.py");
    if((INT_PTR)ShellExecuteW(Handle,L"open",L"pythonw.exe",(L"\""+path+L"\"").c_str(),NULL,SW_SHOWNORMAL)<=32)
        ShowMessage(L"Запустите python tables.py из каталога Lab4");
}
