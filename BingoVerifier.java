import java.util.*;
import java.io.*;

public class BingoVerifier {
    public static void main(String[] args) throws IOException {
        Scanner in = new Scanner(System.in);
        // don't use the text file as input: copy and paste in Run I/O

        int[][] scoreboard = new int[5][5];
        int[][] yourCard = new int[5][5];
        ArrayList<Integer> drawnNumbers = new ArrayList<Integer>();

        // Place most of the main body's code in while.hasNext for multiple test cases,
        // Filling the Scoreboard Array
        while (in.hasNext()) {
            boolean straightPattern = true;
            for (int i = 0; i < 5; i++) {
                for (int j = 0; j < 5; j++) {
                    int scoreNum = in.nextInt();
                    if (scoreNum == 4) {
                        straightPattern = false;
                    }
                    scoreboard[i][j] = scoreNum;
                }
            }

            // Filling the Drawn Numbers
            in.nextLine();
            in.nextLine();
            String drawnString = in.nextLine();
            String[] drawnArr = drawnString.split(" ");
            for (String str : drawnArr) {// parse the String array to an integer ArrayList
                int num = Integer.parseInt(str);
                drawnNumbers.add(num);
            }

            // Reading the Card
            in.nextLine();
            for (int i = 0; i < 5; i++) {
                for (int j = 0; j < 5; j++) {
                    int yourNum = in.nextInt();
                    yourCard[i][j] = yourNum;
                }
            }

            // Iterating the card numbers and drawn numbers (checks for winning numbers)
            ArrayList<Integer> goodNumbers = new ArrayList<Integer>();
            goodNumbers.add(0);

            for (int i = 0; i < drawnNumbers.size(); i++) {
                for (int row = 0; row < 5; row++) {
                    for (int col = 0; col < 5; col++) {
                        int val = drawnNumbers.get(i);
                        if (val == yourCard[row][col]) {
                            goodNumbers.add(val);
                        }
                    }
                }
            }

            // Convert the scoreboard values to the yourCard values
            ArrayList<ArrayList<Integer>> winningSetArrayList = new ArrayList<ArrayList<Integer>>();

            if (straightPattern) {// produces winningNumbers for a straight pattern
                ArrayList<Integer> winningNumbers = new ArrayList<Integer>();
                for (int i = 0; i < 5; i++) {
                    for (int j = 0; j < 5; j++) {
                        if (scoreboard[i][j] != 0) {
                            winningNumbers.add(yourCard[i][j]);
                        }
                    }
                }
                winningSetArrayList.add(winningNumbers);
            } else {// produces winningNumbers for crazy patterns (rotations)
                for (int r = 0; r < 4; r++) {
                    ArrayList<Integer> winningNumbers = new ArrayList<Integer>();
                    for (int i = 0; i < 5; i++) {
                        for (int j = 0; j < 5; j++) {
                            if (scoreboard[i][j] != 0) {
                                winningNumbers.add(yourCard[i][j]);
                            }
                        }
                    }
                    winningSetArrayList.add(winningNumbers);
                    rotateClockwise(scoreboard);

                }
            }

            // Valid Bingo or No Bingo
            // Compare winningNumbers and goodNumbers
            int lastDrawn = drawnNumbers.get(drawnNumbers.size() - 1);

            boolean isValid = false;

            for (int r = 0; r < winningSetArrayList.size(); r++) {
                ArrayList<Integer> winningNumbers = winningSetArrayList.get(r);
                boolean validity = patternValid(winningNumbers, goodNumbers, lastDrawn);
                isValid = validity || isValid; // validity is a boolean variable
            }

            if (isValid) {
                System.out.println("VALID BINGO");
            } else {
                System.out.println("NO BINGO");
            }

            drawnNumbers.clear();// resets the drawnNumbers arrayList at the end of the while loop's iteration
        }

        // End the Scanner variable
        in.close();

    }

    // Create a Rotation function for Crazy patterns
    public static void rotateClockwise(int[][] arr) {
        int size = arr.length;

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < i; j++) {
                int temp = arr[i][j];
                arr[i][j] = arr[j][i];
                arr[j][i] = temp;
            }
        }

        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size / 2; j++) {
                int temp = arr[i][j];
                arr[i][j] = arr[i][size - j - 1];
                arr[i][size - j - 1] = temp;
            }
        }
    }

    public static boolean patternValid(ArrayList<Integer> winningNumbers, ArrayList<Integer> goodNumbers,
            int lastDrawn) {
        int patternTrack = 0;

        boolean isLastNumValid = false;
        for (int i = 0; i < winningNumbers.size(); i++) {
            /*
             * 2. Check lastDrawn number agains winningNumbers as it has to be part of the
             * pattern(scoreboard);
             */
            if (winningNumbers.get(i) == lastDrawn) {
                isLastNumValid = true;
            }
            for (int j = 0; j < goodNumbers.size(); j++) {
                if (winningNumbers.get(i) == goodNumbers.get(j)) {
                    patternTrack++;
                }
            }
        }
        /*
         * 1. Either create a Set to handle the dublicates or make patternTrack >=
         * winningNumbers.size();
         */
        boolean patternValidity = patternTrack >= winningNumbers.size();
        // boolean isLastNumValid = goodNumbers.get(goodNumbers.size() - 1) ==
        // lastDrawn;

        return (patternValidity && isLastNumValid);
    }

    public static void printArray(int[][] arr) {
        for (int[] row : arr) {
            for (int val : row) {
                System.out.print(val + " ");
            }
            System.out.println();
        }
    }
}