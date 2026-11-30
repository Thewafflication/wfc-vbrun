Attribute VB_Name = "Program"
Option Explicit

' Strings: the string functions and statements of the VBA library.

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Sub Main()
    Dim s As String, t As String, i As Long, parts() As String
    f = FreeFile
    Open "output.txt" For Output As #f

    s = "  The quick brown fox  "
    Say "[" & Trim$(s) & "][" & LTrim$(s) & "][" & RTrim$(s) & "]"
    s = Trim$(s)
    Say UCase$(s) & "|" & LCase$(s) & "|" & Len(s)
    Say Left$(s, 3) & "|" & Right$(s, 3) & "|" & Mid$(s, 5, 5) & "|" & Mid$(s, 11)
    Say InStr(s, "o") & " " & InStr(14, s, "o") & " " & InStrRev(s, "o") & " " & InStr(1, s, "QUICK", vbTextCompare)
    Say Replace(s, "o", "0") & "|" & Replace(s, "O", "*", , , vbTextCompare)
    Say StrReverse(s) & "|" & Space$(3) & "|" & String$(4, "x") & "|" & String$(2, 65)
    Say Asc("A") & " " & Chr$(97) & " " & AscW("z") & " " & ChrW$(66)
    t = s
    Mid$(t, 5, 5) = "QUICK"
    Say t
    parts = Split("a,b,,c", ",")
    Say UBound(parts) & ":" & Join(parts, "+")
    Say StrComp("abc", "ABC") & " " & StrComp("abc", "ABC", vbTextCompare) & " " & StrComp("a", "b")
    Say ("abc" Like "a*") & " " & ("abc" Like "a?d") & " " & ("B7" Like "[A-C]#")
    Say LCase$(Hex$(255)) & " " & Oct$(8) & " " & Str$(42) & " " & CStr(-7)
    Say Format$(1234.5, "0.00") & " " & Format$(0.125, "0.0%") & " " & Format$("abc", ">")
    Say StrConv("hello world", vbProperCase) & "|" & LenB("abc")
    s = ""
    For i = 1 To 10
        s = s & Chr$(64 + i)
    Next i
    Say s & " " & (s = "ABCDEFGHIJ") & " " & ("a" < "b")
    Close #f
End Sub
