param([Parameter(Mandatory=$true)][string]$Output)
$Output=[IO.Path]::GetFullPath($Output)
if(Test-Path -LiteralPath $Output){throw 'Synthetic fixture already exists'}
$voice=New-Object -ComObject SAPI.SpVoice
$stream=New-Object -ComObject SAPI.SpFileStream
try {
 $stream.Open($Output,3,$false)
 $voice.AudioOutputStream=$stream
 $null=$voice.Speak('This is a voice processing test. Clear speech, soft consonants and strong vowels. The background noise should be reduced without cutting off the words.')
}finally{$stream.Close()}
