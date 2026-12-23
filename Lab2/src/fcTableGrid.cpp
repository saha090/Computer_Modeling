#include <vcl.h>
#pragma hdrstop
#include "fcTableGrid.h"
#include "fcHygViewer.h"
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm2 *Form2;
__fastcall TForm2::TForm2(TComponent *owner): TForm(owner) {}

void __fastcall TForm2::FormCreate(TObject *Sender) {
    Caption=L"Stars.csv  •  Исходные данные HYG";
    Font->Height=-ScaleValue(16);
    Constraints->MinWidth=ScaleValue(640);
    Constraints->MinHeight=ScaleValue(420);
    TPanel *bar=new TPanel(this);
    bar->Parent=this; bar->Align=alTop; bar->Height=ScaleValue(66);
    query=new TEdit(this); query->Parent=bar;
    query->SetBounds(ScaleValue(16),ScaleValue(17),ScaleValue(380),ScaleValue(32));
    query->TextHint=L"Имя или фрагмент строки";
    TButton *next=new TButton(this); next->Parent=bar;
    next->SetBounds(ScaleValue(410),ScaleValue(14),ScaleValue(172),ScaleValue(38)); next->Caption=L"Найти далее";
    next->Default=true; next->OnClick=findNext;
    detail=new TMemo(this); detail->Parent=this;
    detail->Align=alBottom; detail->Height=ScaleValue(174);
    detail->ReadOnly=true; detail->ScrollBars=ssVertical;
    rows=new TListBox(this); rows->Parent=this; rows->Style=lbVirtual;
    rows->OnData=getLine; rows->Align=alClient;
    rows->Font->Name=L"Consolas"; rows->Font->Height=-ScaleValue(16);
    rows->ScrollWidth=ScaleValue(5200); rows->Count=FormViewerHYG->lines->Count;
    rows->OnClick=selectLine;
    rows->ItemIndex=1; selectLine(this);
}
void __fastcall TForm2::getLine(TWinControl*,int i,UnicodeString &s) {
    s=FormViewerHYG->lines->Strings[i];
}
void __fastcall TForm2::selectLine(TObject*) {
    if(rows->ItemIndex>=0) detail->Text=FormViewerHYG->lines->Strings[0]+L"\r\n\r\n"+
        FormViewerHYG->lines->Strings[rows->ItemIndex];
}
void __fastcall TForm2::findNext(TObject*) {
    UnicodeString key=query->Text.Trim().LowerCase();
    if(key.IsEmpty()) return;
    for(int k=1;k<=rows->Count;++k) {
        int i=(rows->ItemIndex+k)%rows->Count;
        if(FormViewerHYG->lines->Strings[i].LowerCase().Pos(key)) {
            rows->ItemIndex=i; selectLine(this); return;
        }
    }
    ShowMessage(L"Совпадений нет");
}
