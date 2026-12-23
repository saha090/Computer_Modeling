#pragma once
#include <vcl.h>
class TForm2 : public TForm {
__published:
    void __fastcall FormCreate(TObject *Sender);
private:
    TListBox *rows;
    TEdit *query;
    TMemo *detail;
    void __fastcall getLine(TWinControl*,int,UnicodeString&);
    void __fastcall findNext(TObject*);
    void __fastcall selectLine(TObject*);
public:
    __fastcall TForm2(TComponent *Owner);
};
extern PACKAGE TForm2 *Form2;
