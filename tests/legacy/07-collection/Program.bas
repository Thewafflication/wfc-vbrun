Attribute VB_Name = "Program"
Option Explicit

' The VBA Collection object and late-bound calls on it.

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Sub Main()
    Dim c As Collection, item As Variant, s As String, o As Object
    f = FreeFile
    Open "output.txt" For Output As #f

    Set c = New Collection
    c.Add "one", "k1"
    c.Add "two", "k2"
    c.Add "zero", "k0", 1
    c.Add 3.5
    Say c.Count & " " & c(1) & " " & c("k2") & " " & c.Item(4)
    c.Remove "k1"
    s = ""
    For Each item In c
        s = s & item & ","
    Next item
    Say s
    On Error Resume Next
    c.Add "dup", "k2"
    Say "dup " & Err.Number
    Err.Clear
    s = c("missing")
    Say "missing " & Err.Number
    On Error GoTo 0
    Set o = c
    Say "late " & o.Count & " " & o.Item(1) & " " & TypeName(o) & " " & (o Is c)
    Set c = Nothing
    Say "nothing " & (c Is Nothing) & " " & o.Count
    Close #f
End Sub
