def numberToEnglish(n):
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

    if n < 1: 
        print("Invalid number!")
    
    if n in preNum:
        print(preNum[n])
        return

    if n > 10 and n < 20:
        print(preNum[n % 10] + 'teen')
    elif n < 100:
        print(preNum[int(n / 10) * 10] + ' ' + preNum[n % 10])
    elif n == 100:
        print('One hundred')

for i in range(1, 101):
    numberToEnglish(i)