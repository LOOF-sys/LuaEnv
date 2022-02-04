mainCode = [[
    function invertTable(tbl)
    local intbl = {}
    for k,v in pairs(tbl) do
        intbl[v] = k
    end
    return intbl
end
local chars = {
    VhDbkjy92 = "a",
    FLk28S = "b",
    nCVjS2 = "c",
    VkjDHU2 = "d",
    vNL389 = "e",
    kponguu = "f",
    S5627rD = "g",
    kioDy37 = "h",
    lOooik8 = "i",
    jhCNSk2 = "j",
    lpomoI = "k",
    kDHUWI2 = "l",
    AQREw16 = "m",
    BJKNFTK2 = "n",
    LFJKIO3 = "o",
    lpOIPP2 = "p",
    AZXAwq1 = "q",
    NVNBEw2 = "r",
    LJBKLJW32 = "s",
    SVHJhjGEU2 = "t",
    GDhbu21 = "u",
    ZVVSQANMhj13 = "v",
    XSAHJru3g2ioW = "w",
    CJHDGEWUy2781 = "x",
    LGIureitg4o83 = "y",
    XBHJWFDGWQYtf2671 = "z",
    hhIKUDHUWY7i2 = "A",
    ncJKFHJy7843r = "B",
    pCPIPOIOuO2 = "C",
    ZCFGQADSe5E2 = "D",
    nvJKFHWIUFYCSIOD92 = "E",
    PPOIPOPOUIehi2 = "F",
    mMNNCHSGJK = "G",
    XVGHFDQRTEWRY227887 = "H",
    tYSUTUYYUncwq = "I",
    opIPOIODWI = "J",
    cVDvgvhvgDWJ = "K",
    lPOIPIoXNJKA = "L",
    XvxCFGSCfgA = "M",
    bVVCVGH2 = "N",
    LolMissedOne = "O",
    iIOoOEOPWEI = "P",
    kISWUHHukduw = "Q",
    jHHdbDHJbh = "R",
    ZAsguGSYuq1 = "S",
    llIOjioJFUIt = "T",
    YHDFYUUHWUhui = "U",
    BJHBWHdbywudyui2 = "V",
    poODdiohwawhpo = "W",
    iufeuifhuYfE34 = "X",
    xvHGVGHWVj10 = "Y",
    l23BHDJgfk = "Z",
    QUIWtiw273 = " ",
    VJHDWHk210 = "1",
    KOKBKRIu89 = "2",
    BJHDBWJHg67 = "3",
    ZFGXCcdfcgwhvh2y = "4",
    KJNLRJHIjiflfejwui = "5",
    oIFIuuYREy78 = "6",
    FDgDGgyududuk2 = "7",
    POOoppOIOI = "8",
    UYE5t62 = "9",
    ZvXVhjsgGYUSTui = "0",
    cbjkDGJHEWUiey2789BHD = "!",
    CJWGdjkJHKAgygei2 = "@",
    IIDHUWIHiudhCm = "#",
    CvSJFNlkKLOo39 = "$",
    uIUNDJbxxAAq = "%",
    AAYEyuyuXBUISUp1p28 = "^",
    CfDFHYEudnQAAwoeo = "&",
    oOiEIEDHUbCK = "*",
    LlOlOSKDJKIQjl1293s = "(",
    poEPODIPcJHbhjqxS = ")",
    jCJSzmZNxhS = "-",
    iIEockScSoe3 = "_",
    SfxVAjwo2 = "=",
    cBDHWJ2495d = "+",
    CBHJDBk24uiDl = "[",
    hFGgdUHJ45 = "]",
    pOodNJSBHkj2 = "\\",
    ZvGHVSDHGVjh = "|",
    CJBSJHHJB2qbjkheh2k = "\"",
    vcJHDbvjdg3bjkghKD = "/",
    cnbBJKDHKKHj2iku002 = "?",
    yEYUuEUbhJBSZHQKQ = "{",
    XvcFDf2jr889 = "}",
    gDHhDG2221uiy7 = ";",
    yUEuu289SghFQTfvhxC = ":",
    ZrWeWEwrqrw764327gDG = "`",
    CFDFDFEtduHHDhfu32j = "~",
    cHARy3h4hui3 = "'",
    chDGUYe390jnhS = ".",
    pOdjOIoi3 = "<",
    kVJJ22d = ">",
    lKkoDK136 = ",",
    bCJHBJHKSYgiu26iDb = "\n",
}
local invertedChars = invertTable(chars)
function serialize(str)
    local output = ""
    for i=1,#str do
        local char = str:sub(i,i)
        output = output..(invertedChars[char] or "QUIWtiw273")
    end
    return output
end

function deserialize(str)
    local output = ""
    while (str ~= "") do
        for k,v in pairs(chars) do
            local chunk = str:sub(1, #k)
            if(chars[chunk] ~= nil)then
                output = output .. chars[chunk]
                str = str:sub(#chunk + 1, #str)
                break
            end
        end
    end
    return output
end
]]
io.open("C:\\Users\\mydad\\Downloads\\output.txt"):write(serialize(serialize(serialize(mainCode))))
print("written.")