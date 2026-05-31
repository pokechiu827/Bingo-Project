def main():
    #Creating and Filling in Scoreboard
    try:
        while True:
            straightPattern = True
            scoreboard = []
            for i in range(5):
                row = input().split()
                scoreRow = [int(value) for value in row]
                if(4 in scoreRow):
                    straightPattern = False
                scoreboard.append(scoreRow)
            input()
            
            #Creating and Filling in Drawn Numbers
            drawnNumbers = []
            row = input().split()
            # the code in the square brackets is a generator object; the brackets make it a list
            drawnNumbers = [int(value) for value in row]
            input()
        
            #Creating and Filling in Card Values
            yourCard = []
            for i in range(5):
                row = input().split()
                yourCard.append([int(value) for value in row])
        
            #Iterating the card numbers and drawn numbers (checks for good numbers)
            goodNumbers = []
            goodNumbers.append(0)
            for value in drawnNumbers:
                for row in yourCard:
                    if value in row:
                        goodNumbers.append(value)
        
            #Convert scoreboard values to yourCard values
            winningSetArrayList = []
            if(straightPattern):
                winningNumbers = []
                for i in range(5):
                    for j in range(5):
                        if scoreboard[i][j] != 0:
                            winningNumbers.append(yourCard[i][j])
            
                winningSetArrayList.append(winningNumbers)
            else:
                for r in range(4):
                    winningNumbers = []
                    for i in range(5):
                        for j in range(5):
                            if(scoreboard[i][j] != 0):
                                winningNumbers.append(yourCard[i][j])
                    winningSetArrayList.append(winningNumbers)
                    rotateClockwise(scoreboard)
            
            #Valid Bingo or No Bingo
            lastDrawn = drawnNumbers[-1]
            isValid = False
            for winningNumbers in winningSetArrayList:
                validity = patternValid(winningNumbers, goodNumbers, lastDrawn)
                isValid = validity or isValid
            if(isValid):
                print("VALID BINGO!")
            else:
                print("NO BINGO!")
    except EOFError:
        exit()
    
#Create a Rotation function for Crazy patterns
def rotateClockwise(arr):
    size = len(arr)
    for i in range(size):
        for j in range(i):
            temp = arr[i][j]
            arr[i][j] = arr[j][i]
            arr[j][i] = temp
    for i in range(size):
        for j in range(int(size/2)):
            temp = arr[i][j]
            arr[i][j] = arr[i][size - j - 1]
            arr[i][size - j - 1] = temp
            

def patternValid(winningNumbers, goodNumbers, lastDrawn):
    patternTrack = 0
    isLastNumValid = False
    for winningNumber in winningNumbers:
        if winningNumber == lastDrawn:
            isLastNumValid = True
        for goodNumber in goodNumbers:
            if winningNumber == goodNumber:
                patternTrack = patternTrack + 1
    patternValidity = patternTrack >= len(winningNumbers)
    return (patternValidity and isLastNumValid)
    
main()