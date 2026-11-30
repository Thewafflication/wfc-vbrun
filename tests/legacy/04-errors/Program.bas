Attribute VB_Name = "Program"
Option Explicit

' Errors and control flow: On Error, Resume, Err, GoSub, Select Case,
' loops, Static and line numbers.

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Private Function Divide(ByVal a As Long, ByVal b As Long) As String
    On Error GoTo Failed
    Divide = CStr(a \ b)
    Exit Function
Failed:
    Divide = "error " & Err.Number & ": " & Err.Description
End Function

Private Function Retry() As Long
    Dim divisor As Long
    On Error GoTo Repair
    Retry = 100 \ divisor
    Exit Function
Repair:
    divisor = 4
    Resume
End Function

Private Function Bump(n As Long) As Long
    n = n + 1
    Bump = n
End Function

Private Function Counter() As Long
    Static n As Long
    n = n + 1
    Counter = n
End Function

Private Sub Raiser()
    Err.Raise 1001, "Raiser", "custom failure"
End Sub

Private Function Grade(ByVal score As Long) As String
    Select Case score
        Case Is >= 90: Grade = "A"
        Case 80 To 89: Grade = "B"
        Case 70, 71, 72: Grade = "C-"
        Case Else: Grade = "F"
    End Select
End Function

Sub Main()
    Dim i As Long, s As String, x As Long
    f = FreeFile
    Open "output.txt" For Output As #f

    Say Divide(10, 2) & " / " & Divide(1, 0)
    Say "retry " & Retry()
    Say Counter() & Counter() & Counter()
    On Error Resume Next
    Raiser
    Say Err.Number & " " & Err.Source & " " & Err.Description
    Err.Clear
    x = CLng("not a number")
    Say "after " & Err.Number
    Err.Clear
    On Error GoTo 0

    On Error GoTo Numbered
10  x = 1
20  x = x / 0
30  Say "not reached"
Numbered:
    Say "line " & Erl & " error " & Err.Number
    Resume Continue
Continue:
    On Error GoTo 0

    s = ""
    For i = 1 To 4
        GoSub Append
    Next i
    Say s
    Say Grade(95) & Grade(85) & Grade(71) & Grade(10)
    i = 0
    Do While i < 100
        i = i + 7
        If i > 50 Then Exit Do
    Loop
    Say "do " & i
    i = 0
    Do
        i = i + 1
    Loop Until i * i > 200
    Say "until " & i
    i = 10
    While i > 0
        i = i - 3
    Wend
    Say "wend " & i
    For i = 10 To 1 Step -4
        s = s & i & ";"
    Next i
    Say s & " " & IIf(i < 0, "neg", "pos") & " " & Choose(2, "a", "b", "c") & " " & Switch(False, 1, True, 2)
    Close #f
    Exit Sub
Append:
    s = s & "<" & i & ">"
    Return
End Sub
