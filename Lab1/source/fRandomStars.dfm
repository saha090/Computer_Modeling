object Form1: TForm1
  Left = 0
  Top = 0
  Margins.Left = 2
  Margins.Top = 2
  Margins.Right = 2
  Margins.Bottom = 2
  BorderIcons = [biSystemMenu, biMinimize]
  Caption = #1051#1072#1073#1086#1088#1072#1090#1086#1088#1085#1072#1103#32#1088#1072#1073#1086#1090#1072#32#8470#49#32#8212#32#1044#1091#1088#1072#1074#1082#1080#1085#32#1040#1088#1090#1105#1084#32#1057#1077#1088#1075#1077#1077#1074#1080#1095
  ClientHeight = 656
  ClientWidth = 932
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  Menu = MainMenu1
  Position = poScreenCenter
  OnCreate = FormCreate
  TextHeight = 13
  object StatusBar1: TStatusBar
    Left = 0
    Top = 637
    Width = 932
    Height = 19
    Panels = <
      item
        Text = #1042#1088#1077#1084#1103' '#1086#1087#1077#1088#1072#1094#1080#1080':'
        Width = 600
      end
      item
        Text = 'FPS:'
        Width = 50
      end>
    ExplicitTop = 401
    ExplicitWidth = 780
  end
  object PanelLeft: TPanel
    Left = 712
    Top = 0
    Width = 220
    Height = 637
    Align = alRight
    TabOrder = 1
    ExplicitLeft = 594
    ExplicitHeight = 401
    object ButtonClear: TButton
      Left = 16
      Top = 584
      Width = 188
      Height = 32
      Caption = #1054#1095#1080#1089#1090#1080#1090#1100' '#1082#1086#1085#1090#1077#1081#1085#1077#1088
      TabOrder = 7
      OnClick = ButtonClearClick
    end
    object rgBlock: TRadioGroup
      Left = 16
      Top = 56
      Width = 188
      Height = 194
      Caption = #1041#1083#1086#1082
      ItemIndex = 0
      Items.Strings = (
        #1050#1091#1073
        #1064#1072#1088
        #1057#1092#1077#1088#1072
        #1062#1080#1083#1080#1085#1076#1088
        #1055#1086#1074'.'#1094#1080#1083#1080#1085#1076#1088#1072
        #1050#1086#1085#1091#1089)
      TabOrder = 2
    end
    object btnDraw: TButton
      Left = 16
      Top = 538
      Width = 188
      Height = 32
      Caption = #1055#1086#1089#1090#1088#1086#1080#1090#1100
      TabOrder = 6
      OnClick = btnDrawClick
    end
    object seNStars: TSpinEdit
      Left = 108
      Top = 16
      Width = 96
      Height = 24
      MaxValue = 1000000
      MinValue = 1
      TabOrder = 1
      Value = 100000
    end
    object StaticText1: TStaticText
      Left = 16
      Top = 21
      Width = 66
      Height = 17
      Caption = #1063#1080#1089#1083#1086' '#1079#1074#1105#1079#1076
      TabOrder = 0
    end
    object kind: TRadioGroup
      Left = 16
      Top = 266
      Width = 188
      Height = 78
      Caption = #1054#1073#1098#1077#1082#1090#1099
      ItemIndex = 0
      Items.Strings = (
        #1058#1086#1095#1082#1080#32#82#71#66#65
        #1057#1092#1077#1088#1099#32#84#71#76#83#112#104#101#114#101)
      TabOrder = 3
    end
    object view: TRadioGroup
      Left = 16
      Top = 360
      Width = 188
      Height = 78
      Caption = #1050#1072#1084#1077#1088#1072
      ItemIndex = 0
      Items.Strings = (
        #1057#1085#1072#1088#1091#1078#1080
        #1042#32#1094#1077#1085#1090#1088#1077)
      TabOrder = 4
    end
    object timed: TCheckBox
      Left = 16
      Top = 454
      Width = 188
      Height = 22
      Caption = #1057#1074#1077#1095#1077#1085#1080#1077#32#49#8211#49#48#48#32#1089
      TabOrder = 5
    end
    object ScaleInfo: TLabel
      Left = 16
      Top = 490
      Width = 188
      Height = 32
      AutoSize = False
      Caption = #88#44#32#89#44#32#90#32#32#32#48#32#8230#32#49#48#50#52#13#10#1064#1072#1075#32#1076#1077#1083#1077#1085#1080#1081#32#49#50#56#32#1077#1076#46
    end
  end
  object Timer1: TTimer
    OnTimer = Timer1Timer
    Left = 348
    Top = 28
  end
  object MainMenu1: TMainMenu
    Left = 549
    Top = 32
    object N1: TMenuItem
      Caption = #1060#1072#1081#1083
      object N4: TMenuItem
        Caption = #1042#1099#1093#1086#1076
      end
    end
    object N2: TMenuItem
      Caption = #1048#1079#1084#1077#1085#1080#1090#1100
    end
    object N3: TMenuItem
      Caption = #1055#1086#1084#1086#1097#1100
    end
  end
end
