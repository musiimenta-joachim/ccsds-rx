$ErrorActionPreference = "Stop"
$issues = Get-ChildItem -Path ".github/milestone-issues" -Filter "*.md" | Sort-Object Name
foreach ($f in $issues) {
    $title = (Get-Content $f.FullName -TotalCount 1).TrimStart('#', ' ')
    Write-Host "Creating issue: $title"
    gh issue create --title $title --body-file $f.FullName
}
