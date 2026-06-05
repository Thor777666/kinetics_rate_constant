object Form1: TForm1
  Left = 0
  Top = 0
  ClientHeight = 500
  ClientWidth = 800
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OnCreate = FormCreate
  TextHeight = 13
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 200
    Height = 500
    Align = alLeft
    TabOrder = 0
    ExplicitHeight = 492
    object GroupBox1: TGroupBox
      Left = 5
      Top = 80
      Width = 188
      Height = 200
      Caption = #1042#1074#1086#1076' '#1080#1089#1093#1086#1076#1085#1099#1093' '#1076#1072#1085#1085#1099#1093
      TabOrder = 0
      object Label1: TLabel
        Left = 5
        Top = 20
        Width = 60
        Height = 13
        Caption = #1050#1086#1083'. '#1090#1086#1095#1077#1082':'
      end
      object Label2: TLabel
        Left = 5
        Top = 60
        Width = 33
        Height = 13
        Caption = 'C '#1056#1105' t:'
      end
      object LabeledEdit1: TLabeledEdit
        Left = 5
        Top = 110
        Width = 120
        Height = 21
        EditLabel.Width = 97
        EditLabel.Height = 13
        EditLabel.Caption = #1050#1086#1085#1094#1077#1085#1090#1088#1072#1094#1080#1103' Cb='
        TabOrder = 0
        Text = '0'
      end
      object LabeledEdit2: TLabeledEdit
        Left = 5
        Top = 150
        Width = 120
        Height = 21
        EditLabel.Width = 96
        EditLabel.Height = 13
        EditLabel.Caption = #1050#1086#1085#1094#1077#1085#1090#1088#1072#1094#1080#1103' Cc='
        TabOrder = 1
        Text = '0'
      end
      object Edit1: TEdit
        Left = 5
        Top = 35
        Width = 50
        Height = 21
        TabOrder = 2
        Text = '6'
      end
      object UpDown1: TUpDown
        Left = 55
        Top = 35
        Width = 16
        Height = 21
        Associate = Edit1
        Min = 2
        Position = 6
        TabOrder = 3
        OnClick = UpDown1Click
      end
    end
    object StringGrid1: TStringGrid
      Left = 5
      Top = 290
      Width = 188
      Height = 150
      ColCount = 2
      FixedCols = 0
      RowCount = 7
      Options = [goFixedVertLine, goFixedHorzLine, goVertLine, goHorzLine, goRangeSelect, goEditing]
      TabOrder = 1
    end
    object BitBtn1: TBitBtn
      Left = 5
      Top = 450
      Width = 90
      Height = 30
      Caption = #1043#1088#1072#1092#1080#1082#1080
      TabOrder = 2
      OnClick = BitBtn1Click
    end
    object BitBtn2: TBitBtn
      Left = 100
      Top = 450
      Width = 90
      Height = 30
      Caption = #1042#1099#1093#1086#1076
      TabOrder = 3
    end
  end
  object Panel2: TPanel
    Left = 200
    Top = 0
    Width = 600
    Height = 500
    Align = alClient
    TabOrder = 1
    ExplicitWidth = 598
    ExplicitHeight = 492
    object PaintBox1: TPaintBox
      Left = 5
      Top = 5
      Width = 590
      Height = 490
      OnPaint = PaintBox1Paint
    end
  end
end
