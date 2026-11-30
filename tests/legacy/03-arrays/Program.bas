Attribute VB_Name = "Program"
Option Explicit

' Arrays, Variants and user-defined types.

Private Type Point
    X As Long
    Y As Long
    Name As String
End Type

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Private Function SumOf(values() As Long) As Long
    Dim i As Long
    For i = LBound(values) To UBound(values)
        SumOf = SumOf + values(i)
    Next i
End Function

Private Sub Swap(p As Point)
    Dim t As Long
    t = p.X: p.X = p.Y: p.Y = t
End Sub

Sub Main()
    Dim fixed(1 To 5) As Long, dyn() As Long, grid(2, 3) As Integer
    Dim v As Variant, w As Variant, e As Variant, i As Long, j As Long
    Dim p As Point, pts() As Point, s As String
    f = FreeFile
    Open "output.txt" For Output As #f

    For i = 1 To 5
        fixed(i) = i * 10
    Next i
    Say LBound(fixed) & " " & UBound(fixed) & " " & SumOf(fixed)
    ReDim dyn(3)
    For i = 0 To 3
        dyn(i) = i + 1
    Next i
    ReDim Preserve dyn(5)
    dyn(5) = 100
    Say UBound(dyn) & " " & SumOf(dyn) & " " & dyn(4)
    For i = 0 To 2
        For j = 0 To 3
            grid(i, j) = i * 10 + j
        Next j
    Next i
    Say UBound(grid, 1) & " " & UBound(grid, 2) & " " & grid(2, 3)
    v = Array(1, "two", 3.5, True)
    s = ""
    For Each e In v
        s = s & TypeName(e) & ","
    Next e
    Say UBound(v) & " " & s & " " & IsArray(v)
    v = 5
    w = "5"
    Say VarType(v) & " " & VarType(w) & " " & (v = w) & " " & v + w & " " & v & w
    v = Empty
    Say IsEmpty(v) & " " & IsNull(Null) & " " & VarType(Null) & " " & TypeName(v)
    v = CDec("12345678901234567890")
    Say TypeName(v) & " " & v + 1
    p.X = 3: p.Y = 4: p.Name = "pt"
    Swap p
    Say p.Name & " " & p.X & " " & p.Y
    ReDim pts(2)
    For i = 0 To 2
        pts(i).X = i
        pts(i).Name = "p" & i
    Next i
    Say pts(2).Name & " " & pts(1).X
    Erase dyn
    On Error Resume Next
    i = UBound(dyn)
    Say "erased " & Err.Number
    Close #f
End Sub
