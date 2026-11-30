Attribute VB_Name = "Program"
Option Explicit

' Numbers: integer, floating-point and Currency arithmetic, conversions
' and the math functions.

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Private Function Fact(ByVal n As Long) As Double
    If n <= 1 Then
        Fact = 1
    Else
        Fact = n * Fact(n - 1)
    End If
End Function

Sub Main()
    Dim a As Integer, b As Long, c As Single, d As Double, y As Currency
    Dim k As Byte, i As Long, total As Long
    f = FreeFile
    Open "output.txt" For Output As #f

    a = 17: b = 5
    Say a + b & " " & a - b & " " & a * b & " " & a / b & " " & a \ b & " " & a Mod b & " " & a ^ 2
    b = 2147483647
    Say b & " " & (b - 1) \ 3 & " " & -b
    c = 1.5: d = 2.25
    Say c * d & " " & d / 3 & " " & Sqr(d) & " " & 10 / 4
    y = 1234.5678@
    Say y & " " & y * 2 & " " & y / 3 & " " & CCur(1 / 3)
    Say Int(-2.5) & " " & Fix(-2.5) & " " & Round(2.5) & " " & Round(3.5) & " " & Round(1.2345, 2)
    Say CInt(2.5) & " " & CInt(3.5) & " " & CLng("123") & " " & CDbl("1.5") & " " & Val("12abc") & " " & Val("&H10")
    Say Abs(-3) & " " & Sgn(-3) & " " & Sgn(0) & " " & Sgn(9)
    Say Format$(Atn(1) * 4, "0.000000") & " " & Format$(Exp(1), "0.000000") & " " & Format$(Log(10), "0.000000")
    Say Format$(Sin(1), "0.000000") & " " & Format$(Cos(1), "0.000000") & " " & Format$(Tan(1), "0.000000")
    Say Fact(10) & " " & Fact(20)
    k = 200
    Say k + 55 & " " & (k And 15) & " " & (k Or 1) & " " & (k Xor 255) & " " & (Not 0)
    total = 0
    For i = 1 To 1000
        If i Mod 3 = 0 Or i Mod 5 = 0 Then total = total + i
    Next i
    Say "sum " & total
    Say CBool(5) & " " & CBool(0) & " " & CByte(255) & " " & CSng(0.1) & " " & 0.1 + 0.2
    Say Hex$(-1) & " " & Hex$(&HFF&) & " " & 7 \ 2 & " " & -7 \ 2 & " " & -7 Mod 3
    Close #f
End Sub
