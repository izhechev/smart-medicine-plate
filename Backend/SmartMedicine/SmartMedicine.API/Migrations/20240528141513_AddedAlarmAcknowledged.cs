using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace SmartMedicine.API.Migrations
{
    /// <inheritdoc />
    public partial class AddedAlarmAcknowledged : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.AddColumn<bool>(
                name: "Acknowledged",
                table: "PlateAlarms",
                type: "tinyint(1)",
                nullable: false,
                defaultValue: false);
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropColumn(
                name: "Acknowledged",
                table: "PlateAlarms");
        }
    }
}
