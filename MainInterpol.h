#ifndef MainInterpolH
#define MainInterpolH

#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Grids.hpp>
#include <Buttons.hpp>
#include <ComCtrls.hpp>
#include <Graphics.hpp>
#include <Vcl.Mask.hpp>

class TForm1 : public TForm
{
__published:
    TGroupBox *GroupBox1;
    TStringGrid *StringGrid1;
    TLabel *Label1;
    TLabel *Label2;
    TBitBtn *BitBtn1;
    TBitBtn *BitBtn2;
    TEdit *Edit1;
    TUpDown *UpDown1;
    TLabeledEdit *LabeledEdit1;
    TLabeledEdit *LabeledEdit2;
    TPaintBox *PaintBox1;
    TPanel *Panel1;
    TPanel *Panel2;

    void __fastcall FormCreate(TObject *Sender);
    void __fastcall UpDown1Click(TObject *Sender, TUDBtnType Button);
    void __fastcall BitBtn1Click(TObject *Sender);
    void __fastcall PaintBox1Paint(TObject *Sender);

private:
    double expT[100], expCA[100];
    double calcCA[100], calcCB[100], calcCC[100];
    int pointCount;
    bool dataReady;
    void DrawGraph();

public:
    double k, n, d, r;
    __fastcall TForm1(TComponent* Owner);
};

extern PACKAGE TForm1 *Form1;
#endif
