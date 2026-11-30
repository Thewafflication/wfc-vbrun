Attribute VB_Name = "Program"
Option Explicit

' Declare'd DLL procedures: strings, ByRef arguments, records and a
' missing entry point.

Private Type RECT
    Left As Long
    Top As Long
    Right As Long
    Bottom As Long
End Type

Private Declare Function lstrlenA Lib "kernel32" (ByVal text As String) As Long
Private Declare Function MulDiv Lib "kernel32" (ByVal a As Long, ByVal b As Long, ByVal c As Long) As Long
Private Declare Function GetEnvironmentVariableA Lib "kernel32" (ByVal name As String, ByVal buffer As String, ByVal size As Long) As Long
Private Declare Function SetRect Lib "user32" (r As RECT, ByVal x1 As Long, ByVal y1 As Long, ByVal x2 As Long, ByVal y2 As Long) As Long
Private Declare Function OffsetRect Lib "user32" (r As RECT, ByVal dx As Long, ByVal dy As Long) As Long
Private Declare Sub CopyMemory Lib "kernel32" Alias "RtlMoveMemory" (dest As Any, source As Any, ByVal bytes As Long)
Private Declare Function NoSuchFunction Lib "kernel32" () As Long
Private Declare Function NoSuchLibrary Lib "wfc-no-such-library" () As Long

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Sub Main()
    Dim r As RECT, n As Long, buffer As String, a As Long, b As Long
    f = FreeFile
    Open "output.txt" For Output As #f

    Say lstrlenA("hello, world") & " " & MulDiv(1000, 3, 4)
    buffer = String$(260, 0)
    n = GetEnvironmentVariableA("WFC_LEGACY_NAME", buffer, 260)
    Say "env " & n & " [" & Left$(buffer, n) & "]"
    SetRect r, 1, 2, 30, 40
    OffsetRect r, 10, 10
    Say r.Left & " " & r.Top & " " & r.Right & " " & r.Bottom
    a = 12345
    CopyMemory b, a, 4
    Say "copied " & b
    On Error Resume Next
    n = NoSuchFunction()
    Say Err.Number & " " & Err.Description
    Err.Clear
    n = NoSuchLibrary()
    Say Err.Number & " " & Err.Description
    Close #f
End Sub
