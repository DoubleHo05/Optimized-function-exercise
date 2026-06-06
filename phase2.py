preNum = {
        1: 'One',
        2: 'Two',
        3: 'Three',
        4: 'Four', 
        5: 'Five',
        6: 'Six',
        7: 'Seven',
        8: 'Eight',
        9: 'Nine',
        10: 'Ten',
        11: 'Eleven',
        12: 'Twelve',
        13: 'Thirteen',
        15: 'Fifteen',
        18: 'Eighteen',
        20: 'Twenty',
        30: 'Thirty',
        40: 'Forty',
        50: 'Fifty',
        60: 'Sixty',
        70: 'Seventy',
        80: 'Eighty',
        90: 'Ninety'
    }

def twoDigitNumber(n):
    if n == 0:
        return ''
    
    if n in preNum:
        return preNum[n]
    
    if n > 10 and n < 20:
        return preNum[n % 10] + 'teen'
    else:
        return preNum[int(n / 10) * 10] + ' ' + preNum[n % 10]

def threeDigitNumber(n):
    if n < 100:
        return twoDigitNumber(n)
    
    return preNum[int(n / 100)] + ' Hundred ' + twoDigitNumber(n % 100)



def numberToEnglish(n):
    if n > 1000:
        second = threeDigitNumber(n % 1000)
        first = numberToEnglish(int(n / 1000))
        return first + ' Thousand ' + second
    elif n > 100:
        return threeDigitNumber(n)
    else:
        return twoDigitNumber(n)
