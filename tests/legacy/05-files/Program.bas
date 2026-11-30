Attribute VB_Name = "Program"
Option Explicit

' Files: sequential, binary and random access, and the file-system
' statements.

Private Type Record
    Id As Long
    Name As String * 8
    Score As Double
End Type

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Sub Main()
    Dim g As Integer, line As String, a As Long, b As String, c As Double
    Dim r As Record, i As Long, bytes() As Byte, n As Integer, name As String
    f = FreeFile
    Open "output.txt" For Output As #f

    On Error Resume Next
    Kill "work\*.*"
    RmDir "work"
    On Error GoTo 0
    MkDir "work"

    g = FreeFile
    Open "work\seq.txt" For Output As #g
    Print #g, "first line"
    Print #g, "a"; Tab(5); "b"; Spc(2); "c"
    Write #g, 42, "quoted, text", 2.5, True
    Close #g
    Open "work\seq.txt" For Append As #g
    Print #g, "appended"
    Close #g
    Open "work\seq.txt" For Input As #g
    Line Input #g, line
    Say line
    Line Input #g, line
    Say "[" & line & "]"
    Input #g, a, b, c
    Say a & "|" & b & "|" & c
    Line Input #g, line
    Say "rest [" & line & "]"
    Line Input #g, line
    Say line & " eof " & EOF(g)
    Close #g
    Say "len " & FileLen("work\seq.txt")

    Open "work\data.bin" For Binary As #g
    Put #g, , 258&
    Put #g, , "xyz"
    Put #g, , 1.5
    Say "lof " & LOF(g) & " seek " & Seek(g)
    Get #g, 1, a
    Say "got " & a
    ReDim bytes(3)
    Get #g, 1, bytes
    Say bytes(0) & " " & bytes(1) & " " & bytes(2) & " " & bytes(3)
    Close #g

    Open "work\rec.dat" For Random As #g Len = Len(r)
    For i = 1 To 3
        r.Id = i
        r.Name = "item" & i
        r.Score = i * 1.25
        Put #g, i, r
    Next i
    Get #g, 2, r
    Say "rec " & r.Id & " [" & r.Name & "] " & r.Score & " count " & LOF(g) \ Len(r)
    Close #g

    Name "work\rec.dat" As "work\renamed.dat"
    name = Dir$("work\*.dat")
    Say "dir " & name & " " & Dir$("work\nothing.*") & "."
    n = 0
    name = Dir$("work\*.*")
    Do While name <> ""
        n = n + 1
        name = Dir$()
    Loop
    Say "files " & n
    Kill "work\*.*"
    RmDir "work"
    Say "gone " & (Dir$("work", vbDirectory) = "")
    Close #f
End Sub
