#include <vcl.h>
#pragma hdrstop

#include "RezultInterpol.h"
#include "MainInterpol.h"
#include <math.h>

#pragma package(smart_init)
#pragma resource "*.dfm"

TForm1 *Form1;

__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner), k(0.0), n(0.0), r(0.0), d(0.0),
      pointCount(0), dataReady(false)
{
}

void __fastcall TForm1::FormCreate(TObject *Sender)
{
    StringGrid1->Cells[0][0] = " C";
    StringGrid1->Cells[1][0] = " t";
}

void __fastcall TForm1::UpDown1Click(TObject *Sender, TUDBtnType Button)
{
    StringGrid1->RowCount = UpDown1->Position + 1;
}

void TForm1::DrawGraph()
{
    TCanvas *c = PaintBox1->Canvas;
    int W = PaintBox1->Width;
    int H = PaintBox1->Height;

    c->Brush->Color = clWhite;
    c->FillRect(Rect(0, 0, W, H));

    if (!dataReady || pointCount < 2) return;

    int left = 55, right = 100, top = 15, bottom = 40;
    int graphW = W - left - right;
    int graphH = H - top - bottom;

    double minT = expT[0];
    double maxT = expT[pointCount - 1];
    double minC = 0;
    double maxC = expCA[0];

    for (int i = 0; i < pointCount; i++) {
        if (calcCB[i] > maxC) maxC = calcCB[i];
        if (calcCC[i] > maxC) maxC = calcCC[i];
        if (expCA[i]  > maxC) maxC = expCA[i];
    }
    maxC *= 1.1;

    auto toX = [&](double t) -> int {
        return left + (int)((t - minT) / (maxT - minT) * graphW);
    };
    auto toY = [&](double c) -> int {
        return top + graphH - (int)((c - minC) / (maxC - minC) * graphH);
    };

    c->Pen->Color = clSilver;
    c->Pen->Width = 1;
    for (int i = 0; i <= 5; i++) {
        int y = top + (int)(graphH * i / 5.0);
        c->MoveTo(left, y);
        c->LineTo(left + graphW, y);
        int x = left + (int)(graphW * i / 5.0);
        c->MoveTo(x, top);
        c->LineTo(x, top + graphH);
    }

    c->Pen->Color = clBlack;
    c->Pen->Width = 2;
    c->MoveTo(left, top);
    c->LineTo(left, top + graphH);
    c->MoveTo(left, top + graphH);
    c->LineTo(left + graphW, top + graphH);

    c->Font->Size = 8;
    c->Font->Color = clBlack;
    c->TextOut(2, top + graphH / 2 - 20, L"C,");
    c->TextOut(2, top + graphH / 2 - 8,  L"моль/л");
    c->TextOut(left + graphW / 2 - 10, top + graphH + 25, L"t, с");

    c->Font->Size = 7;
    c->Pen->Width = 1;
    for (int i = 0; i <= 5; i++) {
        double valC = minC + (maxC - minC) * (5 - i) / 5.0;
        int y = top + (int)(graphH * i / 5.0);
        c->Pen->Color = clBlack;
        c->MoveTo(left - 4, y);
        c->LineTo(left, y);
        c->TextOut(2, y - 6, FloatToStrF(valC, ffFixed, 4, 2));

        double valT = minT + (maxT - minT) * i / 5.0;
        int x = left + (int)(graphW * i / 5.0);
        c->MoveTo(x, top + graphH);
        c->LineTo(x, top + graphH + 4);
        c->TextOut(x - 8, top + graphH + 8,
                   FloatToStrF(valT, ffFixed, 4, 1));
    }

    c->Pen->Color = clBlue;
    c->Pen->Width = 2;
    c->MoveTo(toX(expT[0]), toY(calcCA[0]));
    for (int i = 1; i < pointCount; i++)
        c->LineTo(toX(expT[i]), toY(calcCA[i]));

    c->Pen->Color = clGreen;
    c->Pen->Width = 2;
    c->MoveTo(toX(expT[0]), toY(calcCB[0]));
    for (int i = 1; i < pointCount; i++)
        c->LineTo(toX(expT[i]), toY(calcCB[i]));

    c->Pen->Color = clRed;
    c->Pen->Width = 2;
    c->MoveTo(toX(expT[0]), toY(calcCC[0]));
    for (int i = 1; i < pointCount; i++)
        c->LineTo(toX(expT[i]), toY(calcCC[i]));

    c->Pen->Color = clBlue;
    c->Pen->Width = 2;
    for (int i = 0; i < pointCount; i++) {
        int px = toX(expT[i]);
        int py = toY(expCA[i]);
        c->MoveTo(px - 5, py);
        c->LineTo(px + 5, py);
        c->MoveTo(px, py - 5);
        c->LineTo(px, py + 5);
    }

    c->Font->Size = 8;
    c->Pen->Width = 2;
    int lx = left + graphW + 5;

    c->Pen->Color = clBlue;
    c->MoveTo(lx, 20); c->LineTo(lx + 20, 20);
    c->Font->Color = clBlue;
    c->TextOut(lx + 23, 14, L"CA расч.");

    c->Pen->Color = clGreen;
    c->MoveTo(lx, 38); c->LineTo(lx + 20, 38);
    c->Font->Color = clGreen;
    c->TextOut(lx + 23, 32, L"CB расч.");

    c->Pen->Color = clRed;
    c->MoveTo(lx, 56); c->LineTo(lx + 20, 56);
    c->Font->Color = clRed;
    c->TextOut(lx + 23, 50, L"CC расч.");

    c->Pen->Color = clBlue;
    c->Pen->Width = 2;
    c->MoveTo(lx + 5, 74 - 4); c->LineTo(lx + 5, 74 + 4);
    c->MoveTo(lx, 74); c->LineTo(lx + 10, 74);
    c->Font->Color = clBlue;
    c->TextOut(lx + 23, 68, L"CA эксп.");
}

void __fastcall TForm1::PaintBox1Paint(TObject *Sender)
{
    DrawGraph();
}

void __fastcall TForm1::BitBtn1Click(TObject *Sender)
{
    d = 0.0;
    dataReady = false;
    int i, reg_up(0), reg_down(0);
    double *y, *x;
    double s1(UpDown1->Position - 1);
    double s2(0.0), s3(0.0), s4(0.0), s5(0.0), s6(0.0);
    double ca, cb, cc, t;

    try
    {
        y = new double[UpDown1->Position - 1];
        x = new double[UpDown1->Position - 1];

        if (!y || !x) throw L"НЕТ свободной памяти";

        ca = StringGrid1->Cells[0][1].ToDouble();
        cb = LabeledEdit1->Text.ToDouble();
        cc = LabeledEdit2->Text.ToDouble();

        if (!ca || cb < 0.0 || cc < 0.0)
            throw L"Начальные концентрации должны быть больше 0";

        for (i = 0; i < UpDown1->Position - 1; i++)
        {
            if (StringGrid1->Cells[0][i+1].ToDouble() ==
                StringGrid1->Cells[0][i+2].ToDouble())
                throw L"Концентрация в соседних точках должна быть различна";

            if (StringGrid1->Cells[1][i+1].ToDouble() >=
                StringGrid1->Cells[1][i+2].ToDouble())
                throw L"Нарушение последовательности ввода времени";

            if (StringGrid1->Cells[1][i+1].ToDouble() < 0 ||
                StringGrid1->Cells[0][i+1].ToDouble() < 0)
                throw L"Время и концентрация не могут быть отрицательными";

            if (StringGrid1->Cells[0][i+1].ToDouble() >
                StringGrid1->Cells[0][i+2].ToDouble())
                reg_down++;
            else
                reg_up++;
        }

        for (i = 0; i < UpDown1->Position - 1; i++)
        {
            y[i] = log(fabs(
                StringGrid1->Cells[0][i+2].ToDouble() -
                StringGrid1->Cells[0][i+1].ToDouble()) /
                (StringGrid1->Cells[1][i+2].ToDouble() -
                StringGrid1->Cells[1][i+1].ToDouble()));

            x[i] = log(StringGrid1->Cells[0][i+1].ToDouble());

            s2 += x[i];
            s3 += y[i];
            s4 += x[i] * x[i];
            s5 += x[i] * y[i];
            s6 += y[i] * y[i];
        }

        k = exp((s3*s4 - s2*s5) / (s1*s4 - s2*s2));
        n = (s1*s5 - s2*s3) / (s1*s4 - s2*s2);
        r = (s1*s5 - s2*s3) /
            sqrt((s1*s4 - s2*s2) * (s1*s6 - s3*s3));

        pointCount = UpDown1->Position;
        expT[0]   = StringGrid1->Cells[1][1].ToDouble();
        expCA[0]  = StringGrid1->Cells[0][1].ToDouble();
        calcCA[0] = ca;
        calcCB[0] = cb;
        calcCC[0] = cc;

        for (int i = 1; i < pointCount; i++)
        {
            expT[i]  = StringGrid1->Cells[1][i+1].ToDouble();
            expCA[i] = StringGrid1->Cells[0][i+1].ToDouble();

            if (ca < 0)
                throw L"Модель невозможно описать линейной регрессией";

            t = StringGrid1->Cells[1][i+1].ToDouble() -
                StringGrid1->Cells[1][i].ToDouble();

            calcCB[i] = cb = cb + k * pow(ca, n) * t;
            calcCC[i] = cc = cc + k * 2 * pow(ca, n) * t;

            if (reg_down > reg_up)
                calcCA[i] = ca = ca - k * pow(ca, n) * t;
            else
                calcCA[i] = ca = ca + k * pow(ca, n) * t;

            d += pow(expCA[i] - ca, 2);
        }

        dataReady = true;
        PaintBox1->Invalidate();

        Application->CreateForm(__classid(TForm2), &Form2);
        Form2->ShowModal();

        delete[] y;
        delete[] x;
    }
    catch (const wchar_t* str)
    {
        Application->MessageBox(str, L"Ошибка", MB_ICONERROR | MB_OK);
    }
    catch (EConvertError&)
    {
        Application->MessageBox(
            L"Неправильный тип данных", L"Ошибка", MB_ICONERROR | MB_OK);
    }
    catch (...)
    {
        Application->MessageBox(
            L"Неизвестная ошибка", L"Ошибка", MB_ICONERROR | MB_OK);
    }
}
