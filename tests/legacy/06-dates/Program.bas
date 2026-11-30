Attribute VB_Name = "Program"
Option Explicit

' Dates: building, adding, differences and parts of fixed dates (no clock,
' and only formats that do not depend on the regional settings).

Private f As Integer

Private Sub Say(ByVal text As String)
    Print #f, text
End Sub

Private Function Iso(ByVal d As Date) As String
    Iso = Format$(d, "yyyy-mm-dd hh:nn:ss")
End Function

Sub Main()
    Dim d As Date, e As Date
    f = FreeFile
    Open "output.txt" For Output As #f

    d = DateSerial(2000, 2, 28) + TimeSerial(13, 45, 30)
    Say Iso(d)
    Say Year(d) & " " & Month(d) & " " & Day(d) & " " & Hour(d) & " " & Minute(d) & " " & Second(d)
    Say Weekday(d) & " " & Weekday(d, vbMonday) & " " & DatePart("y", d) & " " & DatePart("q", d) & " " & DatePart("ww", d)
    Say Iso(DateAdd("d", 1, d)) & " " & Iso(DateAdd("m", 1, DateSerial(2001, 1, 31)))
    Say Iso(DateAdd("yyyy", 1, DateSerial(2000, 2, 29))) & " " & Iso(DateAdd("h", -14, d))
    e = DateSerial(2024, 12, 25)
    Say DateDiff("d", d, e) & " " & DateDiff("m", d, e) & " " & DateDiff("yyyy", d, e) & " " & DateDiff("w", d, e)
    Say Iso(DateSerial(2023, 14, 1)) & " " & Iso(DateSerial(2023, 3, 0)) & " " & Iso(#7/4/1976 6:30:00 PM#)
    Say CDbl(DateSerial(1899, 12, 30)) & " " & CDbl(DateSerial(2000, 1, 1)) & " " & CLng(e - d)
    Say Format$(d, "dddd d mmmm yyyy") & " | " & Format$(d, "ddd mmm yy") & " | " & Format$(d, "h:mm AM/PM")
    Say MonthName(3) & " " & WeekdayName(1) & " " & IsDate("2001-02-03") & " " & IsDate("nonsense")
    Say Iso(TimeValue("23:59:59")) & " " & Iso(DateValue("2010-05-06"))
    Close #f
End Sub
