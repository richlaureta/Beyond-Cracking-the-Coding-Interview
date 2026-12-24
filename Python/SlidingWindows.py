from itertools import islice

def most_weekly_sales(sales):
    #Problem 38.1 - Most Weekly Sales
    
    if len(sales) < 7:
        return 0
    
    max_seven_day_sum = sum(islice(sales, 0, 7))
    
    current_sum = max_seven_day_sum
    
    left_index = 0
    right_index = 7
    
    while right_index < len(sales):
        current_sum = current_sum - sales[left_index] + sales[right_index]
        left_index += 1
        
        if current_sum > max_seven_day_sum:
            max_seven_day_sum = current_sum
        
        right_index += 1    
    
    return max_seven_day_sum

#TESTS

def run_most_weekly_sales_tests():
  tests = [
      # Example 1 from the book
      ([0, 3, 7, 12, 10, 5, 0, 1, 0, 15, 12, 11, 1], 44),
      # Example 2 from the book
      ([0, 3, 7, 12], 0),
      # Edge case - empty array
      ([], 0),
      # Edge case - exactly 7 days
      ([1, 2, 3, 4, 5, 6, 7], 28),
      # Edge case - all zeros
      ([0, 0, 0, 0, 0, 0, 0, 0], 0),
  ]
  
  for sales, want in tests:
    got = most_weekly_sales(sales)
    assert got == want, f"\nmost_weekly_sales({sales}): got: {
        got}, want: {want}\n"
  
  print("ALL MOST WEEKLY SALES TESTS PROVIDED HAVE PASSED.")
  
#ALL TESTS

def Run_All_Sliding_Windows_Tests():
    run_most_weekly_sales_tests()
    
    print()
    print("---------------------------------------------------")
    print("ALL SLIDING WINDOWS TESTS IN THE FILE HAVE PASSED. |")
    print("---------------------------------------------------")

if __name__ == "__main__":
    Run_All_Sliding_Windows_Tests()