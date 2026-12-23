#include <vcl.h>
#include <cmath>
#include <cstdlib>
#pragma hdrstop
#include "fcHygViewer.h"
#include "fcTableGrid.h"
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

TFormViewerHYG *FormViewerHYG;
static const double ly=3.261563777;
static const int rates[]={1000,10000,50000,100000};
static const float rgb[][3]={{.32f,.52f,1},{.60f,.79f,1},{1,1,1},
    {1,.95f,.71f},{1,.82f,.24f},{1,.49f,.15f},{1,.23f,.18f},{.47f,.49f,.56f}};

__fastcall TFormViewerHYG::TFormViewerHYG(TComponent *owner): TForm(owner) {}

static int spectral(const char *s,const char *ci) {
    const char *classes="OBAFGKM";
    if(*s && strchr(classes,*s)) return int(strchr(classes,*s)-classes);
    if(!*ci) return 7;
    double b=atof(ci);
    return b<-.30?0:b<0?1:b<.30?2:b<.58?3:b<.81?4:b<1.4?5:6;
}
void TFormViewerHYG::readCatalog() {
    UnicodeString dir=ExtractFilePath(Application->ExeName);
    UnicodeString path=dir+L"..\\..\\data\\Stars.csv";
    if(!FileExists(path)) path=dir+L"data\\Stars.csv";
    lines.reset(new TStringList);
    lines->LoadFromFile(path,TEncoding::UTF8);
    if(lines->Count<2 || lines->Strings[0].Pos(
        L"id,hip,hd,hr,gl,bf,proper,ra,dec,dist,pmra,pmdec,rv,mag,absmag,spect,ci,x,y,z,vx,vy,vz,")!=1)
        throw Exception(L"Ожидается исходная структура hygdata.csv");
    stars.reserve(lines->Count-1);
    for(int i=1;i<lines->Count;++i) {
        UTF8String row=lines->Strings[i];
        if(row.IsEmpty()) continue;
        // Split only the required fields, preserving consecutive delimiters.
        char *fields[23], *p=row.c_str();
        for(int j=0;j<23;++j) {
            fields[j]=p;
            bool quoted=false;
            while(*p && (quoted || *p!=',')) {
                if(*p=='"') quoted=!quoted;
                ++p;
            }
            if(!*p && j<22) throw Exception(UnicodeString(L"Ошибка CSV, строка ")+IntToStr(i+1));
            if(*p) *p++=0;
        }
        Star s;
        s.id=atoi(fields[0]); s.name=UTF8String(fields[6]);
        s.absMag=*fields[14]?atof(fields[14]):6;
        s.type=spectral(fields[15],fields[16]);
        if(!*fields[17] || !*fields[18] || !*fields[19]) continue;
        for(int k=0;k<3;++k) {
            // HYG positions in pc, velocities in pc/year. Keep Sol at the origin.
            s.p[k]=s.id?atof(fields[17+k])*ly:0;
            s.v[k]=s.id?atof(fields[20+k])*ly:0;
        }
        stars.push_back(s);
    }
}
static TLabel *labelAt(TPanel *panel,int y,UnicodeString text,int size=16) {
    TLabel *l=new TLabel(panel); l->Parent=panel;
    l->Left=panel->ScaleValue(20); l->Top=panel->ScaleValue(y);
    l->Font->Height=-panel->ScaleValue(size);
    l->Font->Color=TColor(RGB(223,234,252)); l->Caption=text;
    return l;
}
static TButton *buttonAt(TPanel *panel,int y,UnicodeString text,TNotifyEvent click) {
    TButton *b=new TButton(panel); b->Parent=panel;
    b->SetBounds(panel->ScaleValue(20),panel->ScaleValue(y),panel->Width-2*panel->ScaleValue(20),panel->ScaleValue(38)); b->Caption=text; b->OnClick=click;
    return b;
}
void __fastcall TFormViewerHYG::FormCreate(TObject *Sender) {
    Caption=L"HygViewer  •  Движение звёзд в окрестности Солнца";
    Constraints->MinHeight=ScaleValue(786); Constraints->MinWidth=ScaleValue(860);
    readCatalog();
    TPanel *panel=new TPanel(this); panel->Parent=this;
    panel->Align=alLeft; panel->Width=ScaleValue(294);
    panel->Font->Height=-ScaleValue(16); panel->BevelOuter=bvNone;
    panel->ParentBackground=false; panel->Color=TColor(RGB(21,32,51));
    labelAt(panel,16,L"Каталог HYG",25);
    labelAt(panel,55,L"Ребро куба  1 000 св. лет");
    labelAt(panel,86,UnicodeString(L"Записей   ")+IntToStr(lines->Count-1));
    visible=labelAt(panel,112,L"");
    buttonAt(panel,146,L"Открыть Stars.csv",showData);
    epoch=labelAt(panel,203,L"",20);
    speed=new TComboBox(this); speed->Parent=panel;
    speed->SetBounds(ScaleValue(20),ScaleValue(240),panel->Width-2*ScaleValue(20),ScaleValue(34)); speed->Style=csDropDownList;
    for(int i=0;i<4;i++) speed->Items->Add(IntToStr(rates[i])+L" лет / с");
    speed->ItemIndex=1;
    play=buttonAt(panel,282,L"Старт",toggle);
    buttonAt(panel,328,L"Сброс времени",reset);
    buttonAt(panel,374,L"Исходный ракурс",home);
    labelAt(panel,430,L"Спектральные классы",19);
    const wchar_t *names[]={L"O   голубые",L"B   бело-голубые",L"A   белые",
        L"F   жёлто-белые",L"G   жёлтые",L"K   оранжевые",L"M   красные",L"—   нет данных"};
    for(int i=0;i<8;i++) labelAt(panel,466+26*i,names[i])->Font->Color=
        i==0?TColor(RGB(109,165,255)):i==6?TColor(RGB(255,111,102)):
        i==7?TColor(RGB(176,187,209)):TColor(RGB(int(255*rgb[i][0]),int(255*rgb[i][1]),int(255*rgb[i][2])));
    labelAt(panel,690,L"ЛКМ  ·  вращение",15);
    labelAt(panel,716,L"Колесо  ·  масштаб",15);

    TGLScene *scene=new TGLScene(this);
    TGLDummyCube *cube=(TGLDummyCube*)scene->Objects->AddNewChild(__classid(TGLDummyCube));
    cube->CubeSize=1000; cube->VisibleAtRunTime=true;
    for(int i=0;i<3;i++) {
        points[i]=(TGLPoints*)cube->AddNewChild(__classid(TGLPoints));
        points[i]->Static=false;
        points[i]->Size=i==2?9:i==1?2:1;
    }
    camera=(TGLCamera*)scene->Objects->AddNewChild(__classid(TGLCamera));
    camera->TargetObject=cube; camera->DepthOfView=10000;
    home(this);
    viewer=new TGLSceneViewer(this); viewer->Camera=camera;
    viewer->Buffer->BackgroundColor=TColor(RGB(3,8,18));
    viewer->Parent=this; viewer->Align=alClient;
    TGLSimpleNavigation *nav=new TGLSimpleNavigation(this);
    nav->Options=TGLSimpleNavigationOptions(); nav->Form=this; nav->GLSceneViewer=viewer;
    timer=new TTimer(this); timer->Enabled=false; timer->Interval=40;
    timer->OnTimer=tick;
    reset(this);
}
void TFormViewerHYG::renderStars() {
    for(int i=0;i<3;++i) {
        points[i]->Positions->Clear(); points[i]->Colors->Clear();
    }
    int count=0;
    for(size_t i=0; i<stars.size(); ++i) {
        const Star &s=stars[i];
        double x=s.p[0]+years*s.v[0], y=s.p[1]+years*s.v[1], z=s.p[2]+years*s.v[2];
        if(fabs(x)>500 || fabs(y)>500 || fabs(z)>500) continue;
        TGLPoints *group=points[s.id==0?2:s.absMag<1?1:0];
        group->Positions->Add(float(x),float(y),float(z));
        const float *c=rgb[s.type];
        group->Colors->AddPoint(c[0],c[1],c[2]);
        ++count;
    }
    visible->Caption=UnicodeString(L"В кубе   ")+IntToStr(count);
    epoch->Caption=UnicodeString(L"Δt  ")+IntToStr((__int64)years)+L" лет";
    viewer->Invalidate();
}
void __fastcall TFormViewerHYG::home(TObject*) {
    camera->Up->SetVector(0,1,0); camera->Position->SetPoint(1100,800,1710);
    camera->FocalLength=102;
    if(viewer) viewer->Invalidate();
}
void __fastcall TFormViewerHYG::showData(TObject*) { Form2->Show(); }
void __fastcall TFormViewerHYG::toggle(TObject*) {
    lastTick=GetTickCount(); timer->Enabled=!timer->Enabled;
    play->Caption=timer->Enabled?L"Пауза":L"Старт";
}
void __fastcall TFormViewerHYG::reset(TObject*) {
    timer->Enabled=false; play->Caption=L"Старт"; years=0; renderStars();
}
void __fastcall TFormViewerHYG::tick(TObject*) {
    DWORD now=GetTickCount();
    years+=(now-lastTick)*.001*rates[speed->ItemIndex]; lastTick=now;
    renderStars();
}
