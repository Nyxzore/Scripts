import java.util.ArrayList;
public class vector_field{

    public static ArrayList<Integer> vector(Integer x, Integer y){
        ArrayList<Integer> vector = new ArrayList<>();
        vector.add(x*x);
        vector.add(y-1);
        return vector;
    }


    public static void instantiate_grid(ArrayList<ArrayList<String>> grid, ArrayList<Integer> leaf, int n, int m){
        for(int i=0; i<n; i++){
            ArrayList<String> row = new ArrayList<>();
            for(int j=0; j<m; j++){
                row.add("*");
            }
            grid.add(row);
        }

        grid.get(leaf.get(0)).set(leaf.get(1), "□");
    }

    public static void main(String args[]){

        ArrayList<ArrayList<String>> grid = new ArrayList<>(); 
        ArrayList<Integer> leaf = new ArrayList<>();
        leaf.add(4);
        leaf.add(7);
        
        instantiate_grid(grid, leaf, 50, 30);

        

        int simulations = 5;
        for (int s=0; s<simulations; s++){
            ArrayList<Integer> new_coords = vector(leaf.get(0), leaf.get(1));
            grid.get(leaf.get(0)).set(leaf.get(1), "*");
            leaf = new_coords;
            grid.get(leaf.get(0)).set(leaf.get(1), "□");


            for (ArrayList<String> row : grid) {
                for (String element : row){
                    System.out.print(element + " ");
                }
            System.out.print('\n');
        }
        }
    }
}